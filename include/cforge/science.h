#ifndef CFORGE_SCIENCE_H
#define CFORGE_SCIENCE_H

#include <stddef.h>

/* SciPy-style numerical methods. int results: 1 ok, 0 fail. */
typedef double (*cf_func)(double x);

int sciBisect(cf_func f, double lo, double hi, double *root);  /* signs must differ */
int sciNewton(cf_func f, double start, double *root);
double sciDerivative(cf_func f, double x);
double sciIntegrate(cf_func f, double a, double b, int steps); /* Simpson's rule */
double sciMinimize(cf_func f, double lo, double hi);           /* one minimum in range */
int sciInterpolate(const double *x, const double *y, size_t n, double at, double *out);
/* solves Ax = b; a is n*n in row order; a and b are overwritten, b becomes x */
int sciSolve(double *a, double *b, size_t n);

#endif
