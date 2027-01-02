#include <math.h>
#include <stdlib.h>
#include "cforge/regression.h"

static void sums(const double *x, const double *y, size_t n,
                 double *mx, double *my, double *sxx, double *syy, double *sxy) {
    *mx = *my = *sxx = *syy = *sxy = 0;
    for (size_t i = 0; i < n; i++) { *mx += x[i] / n; *my += y[i] / n; }
    for (size_t i = 0; i < n; i++) {
        double dx = x[i] - *mx, dy = y[i] - *my;
        *sxx += dx * dx; *syy += dy * dy; *sxy += dx * dy;
    }
}

int statCovariance(const double *x, const double *y, size_t n, double *out) {
    double mx, my, sxx, syy, sxy;
    if (n < 2) return 0;
    sums(x, y, n, &mx, &my, &sxx, &syy, &sxy);
    *out = sxy / (n - 1);
    return 1;
}

int statPearson(const double *x, const double *y, size_t n, double *r) {
    double mx, my, sxx, syy, sxy;
    if (n < 2) return 0;
    sums(x, y, n, &mx, &my, &sxx, &syy, &sxy);
    if (sxx == 0 || syy == 0) return 0;
    *r = sxy / (sqrt(sxx) * sqrt(syy));
    return 1;
}

/* average ranks for ties */
static void ranks(const double *x, size_t n, double *r) {
    for (size_t i = 0; i < n; i++) {
        size_t less = 0, equal = 0;
        for (size_t j = 0; j < n; j++) { less += x[j] < x[i]; equal += x[j] == x[i]; }
        r[i] = less + (equal + 1) / 2.0;
    }
}

int statSpearman(const double *x, const double *y, size_t n, double *rho) {
    if (n < 2) return 0;
    double *r = malloc(2 * n * sizeof *r);
    if (!r) return 0;
    ranks(x, n, r);
    ranks(y, n, r + n);
    int ok = statPearson(r, r + n, n, rho);
    free(r);
    return ok;
}

int statLinearRegression(const double *x, const double *y, size_t n, cf_line *out) {
    double mx, my, sxx, syy, sxy;
    if (n < 2) return 0;
    sums(x, y, n, &mx, &my, &sxx, &syy, &sxy);
    if (sxx == 0) return 0;
    out->slope = sxy / sxx;
    out->intercept = my - out->slope * mx;
    out->r2 = syy == 0 ? 1 : sxy * sxy / (sxx * syy);
    return 1;
}
