#ifndef CFORGE_REGRESSION_H
#define CFORGE_REGRESSION_H

#include <stddef.h>

/* int results: 1 ok, 0 for too few points or no variation. */
typedef struct { double slope, intercept, r2; } cf_line;

int statCovariance(const double *x, const double *y, size_t n, double *out); /* sample */
int statPearson(const double *x, const double *y, size_t n, double *r);
int statSpearman(const double *x, const double *y, size_t n, double *rho);
int statLinearRegression(const double *x, const double *y, size_t n, cf_line *out);

#endif
