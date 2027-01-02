#ifndef CFORGE_HYPOTHESIS_H
#define CFORGE_HYPOTHESIS_H

#include <stddef.h>

/* int results: 1 ok, 0 for invalid data. p is two-sided for z and t,
   upper tail for chi-square and F. */
typedef struct { double statistic, df, p; } cf_test;
typedef struct { double f, df1, df2, p; } cf_effect;
typedef struct { cf_effect rows, cols; } cf_anova2;

int testZ(const double *x, size_t n, double mu, double sigma, cf_test *out);
int testTOneSample(const double *x, size_t n, double mu, cf_test *out);
int testTTwoSample(const double *a, size_t na, const double *b, size_t nb, cf_test *out); /* Welch */
int testTPaired(const double *a, const double *b, size_t n, cf_test *out);
/* two-sided F test for equal variances */
int testFVariance(const double *a, size_t na, const double *b, size_t nb, cf_effect *out);
/* goodness of fit; expected counts must be positive and have the same total */
int testChiSquareFit(const double *observed, const double *expected, size_t n, cf_test *out);
/* independence; table is rows*cols counts in row order; no continuity correction */
int testChiSquareIndependence(const double *table, size_t rows, size_t cols, cf_test *out);
/* one-way classification: groups[i] holds sizes[i] values */
int anovaOneWay(const double *const *groups, const size_t *sizes, size_t k, cf_effect *out);
/* two-way classification, one value per cell; table in row order */
int anovaTwoWay(const double *table, size_t rows, size_t cols, cf_anova2 *out);

#endif
