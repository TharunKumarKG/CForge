#include <math.h>
#include "cforge/numeric.h"

static const cf_matrixd NONE = {NULL, 0, 0};

static cf_matrixd make(int rows, int cols) {
    cf_matrixd m;
    matrixDInit(&m, rows, cols);
    return m;
}

cf_matrixd numArange(double start, double stop, double step) {
    double n = ceil((stop - start) / step);
    if (step == 0 || !(n >= 1 && n <= 100000000)) return NONE;
    cf_matrixd m = make(1, (int)n);
    for (int i = 0; i < m.cols; i++) m.arr[0][i] = start + i * step;
    return m;
}

cf_matrixd numLinspace(double start, double stop, int n) {
    cf_matrixd m = make(1, n);
    for (int i = 0; i < m.cols; i++)
        m.arr[0][i] = n == 1 ? start : start + (stop - start) * i / (n - 1);
    return m;
}

cf_matrixd numReshape(const cf_matrixd *m, int rows, int cols) {
    if (rows <= 0 || cols <= 0 || (long long)rows * cols != (long long)m->rows * m->cols)
        return NONE;
    cf_matrixd r = make(rows, cols);
    if (r.arr)
        for (int i = 0; i < rows * cols; i++)
            r.arr[i / cols][i % cols] = m->arr[i / m->cols][i % m->cols];
    return r;
}

cf_matrixd numSlice(const cf_matrixd *m, int row0, int row1, int col0, int col1) {
    if (row0 < 0 || col0 < 0 || row1 > m->rows || col1 > m->cols) return NONE;
    cf_matrixd r = make(row1 - row0, col1 - col0);
    for (int i = 0; i < r.rows; i++)
        for (int j = 0; j < r.cols; j++) r.arr[i][j] = m->arr[row0 + i][col0 + j];
    return r;
}

cf_matrixd numApply(const cf_matrixd *m, double (*f)(double)) {
    cf_matrixd r = make(m->rows, m->cols);
    for (int i = 0; i < r.rows; i++)
        for (int j = 0; j < r.cols; j++) r.arr[i][j] = f(m->arr[i][j]);
    return r;
}

cf_matrixd numScale(const cf_matrixd *m, double factor, double shift) {
    cf_matrixd r = make(m->rows, m->cols);
    for (int i = 0; i < r.rows; i++)
        for (int j = 0; j < r.cols; j++) r.arr[i][j] = m->arr[i][j] * factor + shift;
    return r;
}

static cf_matrixd pairwise(const cf_matrixd *a, const cf_matrixd *b, int divide) {
    if (a->rows != b->rows || a->cols != b->cols) return NONE;
    cf_matrixd r = make(a->rows, a->cols);
    for (int i = 0; i < r.rows; i++)
        for (int j = 0; j < r.cols; j++)
            r.arr[i][j] = divide ? a->arr[i][j] / b->arr[i][j] : a->arr[i][j] * b->arr[i][j];
    return r;
}

cf_matrixd numMultiply(const cf_matrixd *a, const cf_matrixd *b) { return pairwise(a, b, 0); }
cf_matrixd numDivide(const cf_matrixd *a, const cf_matrixd *b) { return pairwise(a, b, 1); }

cf_matrixd numReduce(const cf_matrixd *m, cf_reduce op, int axis) {
    if (!m->arr || axis < -1 || axis > 1) return NONE;
    int groups = axis == 0 ? m->cols : axis == 1 ? m->rows : 1;
    int length = m->rows * m->cols / groups;
    cf_matrixd r = make(axis == 1 ? groups : 1, axis == 1 ? 1 : groups);
    for (int g = 0; r.arr && g < groups; g++) {
        double sum = 0, mean = 0, sq = 0, lo = INFINITY, hi = -INFINITY;
        for (int k = 0; k < length; k++) {
            double x = axis == 0 ? m->arr[k][g] : axis == 1 ? m->arr[g][k]
                                 : m->arr[k / m->cols][k % m->cols];
            double d = x - mean;
            sum += x; mean += d / (k + 1); sq += d * (x - mean);
            if (x < lo || isnan(x)) lo = x;
            if (x > hi || isnan(x)) hi = x;
        }
        double v[] = {sum, sum / length, lo, hi, sqrt(sq / length), length};
        r.arr[axis == 1 ? g : 0][axis == 1 ? 0 : g] = v[op];
    }
    return r;
}
