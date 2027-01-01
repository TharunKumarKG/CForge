#include <float.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include "cforge/algebra.h"
#include "cforge/matrixd.h"

static const cf_matrixd NONE = {NULL, 0, 0};

int cfMatrixDInit(cf_matrixd *m, int rows, int cols) {
    *m = NONE;
    if (rows <= 0 || cols <= 0) return 0;
    double **a = calloc((size_t)rows, sizeof *a);
    if (!a) return 0;
    *m = (cf_matrixd){a, rows, cols};
    for (int i = 0; i < rows; i++)
        if (!(a[i] = calloc((size_t)cols, sizeof **a))) { cfMatrixDFree(m); return 0; }
    return 1;
}

void cfMatrixDFree(cf_matrixd *m) {
    if (m->arr) for (int i = 0; i < m->rows; i++) free(m->arr[i]);
    free(m->arr);
    *m = NONE;
}

static int inside(const cf_matrixd *m, int r, int c) {
    return r >= 0 && r < m->rows && c >= 0 && c < m->cols;
}

int cfMatrixDGet(const cf_matrixd *m, int r, int c, double *out) {
    if (!inside(m, r, c)) return 0;
    *out = m->arr[r][c];
    return 1;
}

int cfMatrixDSet(cf_matrixd *m, int r, int c, double v) {
    if (!inside(m, r, c)) return 0;
    m->arr[r][c] = v;
    return 1;
}

void cfMatrixDPrint(const cf_matrixd *m) {
    for (int i = 0; i < m->rows; i++) {
        for (int j = 0; j < m->cols; j++) printf("%.4g ", m->arr[i][j]);
        printf("\n");
    }
}

void cfMatrixDFill(cf_matrixd *m, double v) {
    for (int i = 0; i < m->rows; i++)
        for (int j = 0; j < m->cols; j++) m->arr[i][j] = v;
}

void cfMatrixDIdentity(cf_matrixd *m) {
    for (int i = 0; i < m->rows; i++)
        for (int j = 0; j < m->cols; j++) m->arr[i][j] = i == j;
}

void cfMatrixDArrange(cf_matrixd *m, double start, double end, double step) {
    double v = start;
    for (int i = 0; i < m->rows; i++)
        for (int j = 0; j < m->cols; j++, v += step) {
            if (step >= 0 ? v > end : v < end) return;
            m->arr[i][j] = v;
        }
}

static cf_matrixd combine(const cf_matrixd *a, const cf_matrixd *b, double sign) {
    cf_matrixd r = NONE;
    if (a->rows != b->rows || a->cols != b->cols || !cfMatrixDInit(&r, a->rows, a->cols))
        return r;
    for (int i = 0; i < r.rows; i++)
        for (int j = 0; j < r.cols; j++) r.arr[i][j] = a->arr[i][j] + sign * b->arr[i][j];
    return r;
}

cf_matrixd cfMatrixDAdd(const cf_matrixd *a, const cf_matrixd *b) { return combine(a, b, 1); }
cf_matrixd cfMatrixDSub(const cf_matrixd *a, const cf_matrixd *b) { return combine(a, b, -1); }

cf_matrixd cfMatrixDMul(const cf_matrixd *a, const cf_matrixd *b) {
    cf_matrixd r = NONE;
    if (a->cols != b->rows || !cfMatrixDInit(&r, a->rows, b->cols)) return r;
    for (int i = 0; i < r.rows; i++)
        for (int j = 0; j < r.cols; j++)
            for (int k = 0; k < a->cols; k++) r.arr[i][j] += a->arr[i][k] * b->arr[k][j];
    return r;
}

cf_matrixd cfMatrixDTranspose(const cf_matrixd *m) {
    cf_matrixd r;
    if (!cfMatrixDInit(&r, m->cols, m->rows)) return r;
    for (int i = 0; i < m->rows; i++)
        for (int j = 0; j < m->cols; j++) r.arr[j][i] = m->arr[i][j];
    return r;
}

static cf_matrixd copy(const cf_matrixd *m) {
    cf_matrixd r;
    if (!cfMatrixDInit(&r, m->rows, m->cols)) return r;
    for (int i = 0; i < m->rows; i++)
        for (int j = 0; j < m->cols; j++) r.arr[i][j] = m->arr[i][j];
    return r;
}

static double largest(const cf_matrixd *m) {
    double x = 0;
    for (int i = 0; i < m->rows; i++)
        for (int j = 0; j < m->cols; j++) x = fmax(x, fabs(m->arr[i][j]));
    return x;
}

/* Gauss-Jordan with partial pivoting, in place. Returns the rank. Pivot
   columns go in pivots (if not NULL); det gets the signed pivot product. */
static int reduce(cf_matrixd *m, double tol, int *pivots, double *det) {
    int rank = 0;
    double d = 1;
    for (int c = 0; c < m->cols && rank < m->rows; c++) {
        int p = rank;
        for (int i = rank + 1; i < m->rows; i++)
            if (fabs(m->arr[i][c]) > fabs(m->arr[p][c])) p = i;
        if (fabs(m->arr[p][c]) <= tol) continue;
        if (p != rank) {
            double *t = m->arr[p]; m->arr[p] = m->arr[rank]; m->arr[rank] = t;
            d = -d;
        }
        double pv = m->arr[rank][c];
        d *= pv;
        for (int j = 0; j < m->cols; j++) m->arr[rank][j] /= pv;
        for (int i = 0; i < m->rows; i++) {
            if (i == rank) continue;
            double f = m->arr[i][c];
            for (int j = 0; j < m->cols; j++) m->arr[i][j] -= f * m->arr[rank][j];
        }
        if (pivots) pivots[rank] = c;
        rank++;
    }
    if (det) *det = rank == m->rows ? d : 0;
    return rank;
}

static double tolerance(const cf_matrixd *m) {
    return largest(m) * DBL_EPSILON * (m->rows > m->cols ? m->rows : m->cols);
}

int cfMatrixDRank(const cf_matrixd *m) {
    cf_matrixd t = copy(m);
    if (!t.arr) return -1;
    int r = reduce(&t, tolerance(m), NULL, NULL);
    cfMatrixDFree(&t);
    return r;
}

double cfMatrixDDeterminant(const cf_matrixd *m) {
    if (m->rows != m->cols) return 0;
    cf_matrixd t = copy(m);
    if (!t.arr) return 0;
    double det = 0;
    reduce(&t, 0, NULL, &det);
    cfMatrixDFree(&t);
    return det;
}

double cfMatrixDTrace(const cf_matrixd *m) {
    double s = 0;
    if (m->rows == m->cols) for (int i = 0; i < m->rows; i++) s += m->arr[i][i];
    return s;
}

cf_matrixd cfMatrixDAdjoint(const cf_matrixd *m) {
    int n = m->rows;
    cf_matrixd adj = NONE, sub;
    if (n != m->cols || !cfMatrixDInit(&adj, n, n)) return adj;
    if (n == 1) { adj.arr[0][0] = 1; return adj; }
    if (!cfMatrixDInit(&sub, n - 1, n - 1)) { cfMatrixDFree(&adj); return adj; }
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) {
            for (int r = 0; r < n - 1; r++)
                for (int c = 0; c < n - 1; c++)
                    sub.arr[r][c] = m->arr[r + (r >= i)][c + (c >= j)];
            adj.arr[j][i] = ((i + j) % 2 ? -1 : 1) * cfMatrixDDeterminant(&sub);
        }
    cfMatrixDFree(&sub);
    return adj;
}

cf_matrixd cfMatrixDInverse(const cf_matrixd *m) {
    int n = m->rows;
    cf_matrixd aug, inv = NONE;
    if (n != m->cols || !cfMatrixDInit(&aug, n, 2 * n)) return inv;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) aug.arr[i][j] = m->arr[i][j];
        aug.arr[i][n + i] = 1;
    }
    int *piv = calloc((size_t)n, sizeof *piv);
    if (piv) {
        reduce(&aug, tolerance(m), piv, NULL);
        /* invertible only if every pivot is in the left half */
        if (piv[n - 1] == n - 1 && cfMatrixDRank(m) == n && cfMatrixDInit(&inv, n, n))
            for (int i = 0; i < n; i++)
                for (int j = 0; j < n; j++) inv.arr[i][j] = aug.arr[i][n + j];
    }
    free(piv);
    cfMatrixDFree(&aug);
    return inv;
}

cf_matrixd cfMatrixDEigenvalues(const cf_matrixd *m) {
    cf_matrixd out = NONE;
    int n = m->rows;
    if (n != m->cols || (n != 2 && n != 3)) return out;
    cf_root root[3];
    double **a = m->arr;
    if (n == 2) {
        cfSolveQuadratic(1, -cfMatrixDTrace(m),
                           a[0][0] * a[1][1] - a[0][1] * a[1][0], root);
    } else {
        double minors = a[0][0] * a[1][1] - a[0][1] * a[1][0]
                      + a[1][1] * a[2][2] - a[1][2] * a[2][1]
                      + a[0][0] * a[2][2] - a[0][2] * a[2][0];
        cfSolveCubic(1, -cfMatrixDTrace(m), minors, -cfMatrixDDeterminant(m), root);
    }
    for (int i = 0; i < n; i++) if (root[i].im != 0) return out;
    if (cfMatrixDInit(&out, 1, n))
        for (int i = 0; i < n; i++) out.arr[0][i] = root[i].re;
    return out;
}

cf_matrixd cfMatrixDEigenvectors(const cf_matrixd *m) {
    cf_matrixd vals = cfMatrixDEigenvalues(m), vecs = NONE;
    if (!vals.arr) return vecs;
    int n = m->rows;
    double tol = 1e-6 * largest(m);
    if (!cfMatrixDInit(&vecs, n, n)) { cfMatrixDFree(&vals); return vecs; }
    for (int k = 0; k < n; k++) {
        double lambda = vals.arr[0][k];
        cf_matrixd t = copy(m);
        if (!t.arr) { cfMatrixDFree(&vecs); break; }
        for (int i = 0; i < n; i++) t.arr[i][i] -= lambda;
        int piv[3] = {0}, rank = reduce(&t, tol, piv, NULL);
        /* pick a different free column for each repeat of this eigenvalue */
        int repeat = 0;
        for (int j = 0; j < k; j++) repeat += fabs(vals.arr[0][j] - lambda) <= tol;
        int nfree = n - rank, want = nfree ? repeat % nfree : 0, col = n - 1;
        for (int c = 0, seen = 0; c < n; c++) {
            int is_pivot = 0;
            for (int r = 0; r < rank; r++) is_pivot |= piv[r] == c;
            if (!is_pivot && seen++ == want) { col = c; break; }
        }
        double v[3] = {0}, norm = 0;
        v[col] = 1;
        for (int r = 0; r < rank; r++) if (piv[r] != col) v[piv[r]] = -t.arr[r][col];
        for (int i = 0; i < n; i++) norm = hypot(norm, v[i]);
        for (int i = 0; i < n; i++) vecs.arr[i][k] = v[i] / norm;
        cfMatrixDFree(&t);
    }
    cfMatrixDFree(&vals);
    return vecs;
}
