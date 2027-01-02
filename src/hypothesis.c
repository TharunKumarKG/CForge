#include <math.h>
#include <stdlib.h>
#include "cforge/distributions.h"
#include "cforge/hypothesis.h"

static double mean(const double *x, size_t n) {
    double m = 0;
    for (size_t i = 0; i < n; i++) m += x[i] / n;
    return m;
}

static double squares(const double *x, size_t n, double m) {
    double s = 0;
    for (size_t i = 0; i < n; i++) s += (x[i] - m) * (x[i] - m);
    return s;
}

static int tResult(double t, double df, cf_test *out) {
    *out = (cf_test){t, df, 2 * distTCdf(-fabs(t), df)};
    return 1;
}

int testZ(const double *x, size_t n, double mu, double sigma, cf_test *out) {
    if (!n || !(sigma > 0)) return 0;
    double z = (mean(x, n) - mu) / (sigma / sqrt((double)n));
    *out = (cf_test){z, 0, 2 * distNormalCdf(-fabs(z), 0, 1)};
    return 1;
}

int testTOneSample(const double *x, size_t n, double mu, cf_test *out) {
    if (n < 2) return 0;
    double m = mean(x, n), var = squares(x, n, m) / (n - 1);
    if (var == 0) return 0;
    return tResult((m - mu) / sqrt(var / n), n - 1.0, out);
}

int testTTwoSample(const double *a, size_t na, const double *b, size_t nb, cf_test *out) {
    if (na < 2 || nb < 2) return 0;
    double ma = mean(a, na), mb = mean(b, nb);
    double va = squares(a, na, ma) / (na - 1) / na, vb = squares(b, nb, mb) / (nb - 1) / nb;
    if (va + vb == 0) return 0;
    double df = (va + vb) * (va + vb) / (va * va / (na - 1) + vb * vb / (nb - 1));
    return tResult((ma - mb) / sqrt(va + vb), df, out);
}

int testTPaired(const double *a, const double *b, size_t n, cf_test *out) {
    if (n < 2) return 0;
    double *d = malloc(n * sizeof *d);
    if (!d) return 0;
    for (size_t i = 0; i < n; i++) d[i] = a[i] - b[i];
    int ok = testTOneSample(d, n, 0, out);
    free(d);
    return ok;
}

int testFVariance(const double *a, size_t na, const double *b, size_t nb, cf_effect *out) {
    if (na < 2 || nb < 2) return 0;
    double va = squares(a, na, mean(a, na)) / (na - 1);
    double vb = squares(b, nb, mean(b, nb)) / (nb - 1);
    if (va == 0 || vb == 0) return 0;
    double f = va / vb, upper = distFSf(f, na - 1.0, nb - 1.0);
    double lower = distFCdf(f, na - 1.0, nb - 1.0);
    *out = (cf_effect){f, na - 1.0, nb - 1.0, fmin(1, 2 * fmin(upper, lower))};
    return 1;
}

int testChiSquareFit(const double *observed, const double *expected, size_t n, cf_test *out) {
    double chi = 0, so = 0, se = 0;
    if (n < 2) return 0;
    for (size_t i = 0; i < n; i++) {
        if (!(expected[i] > 0) || observed[i] < 0) return 0;
        chi += (observed[i] - expected[i]) * (observed[i] - expected[i]) / expected[i];
        so += observed[i]; se += expected[i];
    }
    if (fabs(so - se) > 1e-8 * se) return 0;
    *out = (cf_test){chi, n - 1.0, distChiSquareSf(chi, n - 1.0)};
    return 1;
}

int testChiSquareIndependence(const double *table, size_t rows, size_t cols, cf_test *out) {
    if (rows < 2 || cols < 2) return 0;
    double *total = calloc(rows + cols, sizeof *total), sum = 0, chi = 0;
    if (!total) return 0;
    int ok = 1;
    for (size_t i = 0; i < rows; i++)
        for (size_t j = 0; j < cols; j++) {
            double v = table[i * cols + j];
            if (v < 0) ok = 0;
            total[i] += v; total[rows + j] += v; sum += v;
        }
    for (size_t i = 0; i < rows + cols; i++) if (!(total[i] > 0)) ok = 0;
    if (ok) {
        for (size_t i = 0; i < rows; i++)
            for (size_t j = 0; j < cols; j++) {
                double e = total[i] * total[rows + j] / sum, d = table[i * cols + j] - e;
                chi += d * d / e;
            }
        double df = (double)(rows - 1) * (cols - 1);
        *out = (cf_test){chi, df, distChiSquareSf(chi, df)};
    }
    free(total);
    return ok;
}

static cf_effect effect(double ss, double df1, double error, double df2) {
    double f = (ss / df1) / (error / df2);
    return (cf_effect){f, df1, df2, distFSf(f, df1, df2)};
}

int anovaOneWay(const double *const *groups, const size_t *sizes, size_t k, cf_effect *out) {
    if (k < 2) return 0;
    size_t total = 0;
    double grand = 0, between = 0, within = 0;
    for (size_t i = 0; i < k; i++) {
        if (!sizes[i]) return 0;
        total += sizes[i];
        for (size_t j = 0; j < sizes[i]; j++) grand += groups[i][j];
    }
    if (total <= k) return 0;
    grand /= total;
    for (size_t i = 0; i < k; i++) {
        double m = mean(groups[i], sizes[i]);
        between += sizes[i] * (m - grand) * (m - grand);
        within += squares(groups[i], sizes[i], m);
    }
    if (within == 0) return 0;
    *out = effect(between, k - 1.0, within, (double)(total - k));
    return 1;
}

int anovaTwoWay(const double *table, size_t rows, size_t cols, cf_anova2 *out) {
    if (rows < 2 || cols < 2) return 0;
    double grand = mean(table, rows * cols), ssr = 0, ssc = 0;
    double sst = squares(table, rows * cols, grand);
    for (size_t i = 0; i < rows; i++) {
        double m = mean(table + i * cols, cols);
        ssr += cols * (m - grand) * (m - grand);
    }
    for (size_t j = 0; j < cols; j++) {
        double m = 0;
        for (size_t i = 0; i < rows; i++) m += table[i * cols + j] / rows;
        ssc += rows * (m - grand) * (m - grand);
    }
    double error = sst - ssr - ssc, dfe = (double)(rows - 1) * (cols - 1);
    if (!(error > 1e-12 * sst)) return 0;
    out->rows = effect(ssr, rows - 1.0, error, dfe);
    out->cols = effect(ssc, cols - 1.0, error, dfe);
    return 1;
}
