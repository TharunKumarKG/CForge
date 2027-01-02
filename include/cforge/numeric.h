#ifndef CFORGE_NUMERIC_H
#define CFORGE_NUMERIC_H

#include <stddef.h>
#include "cforge/matrixd.h"

/* NumPy-style helpers for cf_matrixd. A failed result has arr == NULL;
   free every result with matrixDFree. */
typedef enum { CF_SUM, CF_MEAN, CF_MIN, CF_MAX, CF_STD, CF_COUNT } cf_reduce;

cf_matrixd numArange(double start, double stop, double step);  /* stop excluded */
cf_matrixd numLinspace(double start, double stop, int n);      /* stop included */
cf_matrixd numReshape(const cf_matrixd *m, int rows, int cols);
cf_matrixd numSlice(const cf_matrixd *m, int row0, int row1, int col0, int col1); /* ends excluded */
cf_matrixd numApply(const cf_matrixd *m, double (*f)(double));
cf_matrixd numScale(const cf_matrixd *m, double factor, double shift); /* x*factor+shift */
cf_matrixd numMultiply(const cf_matrixd *a, const cf_matrixd *b);      /* elementwise */
cf_matrixd numDivide(const cf_matrixd *a, const cf_matrixd *b);        /* elementwise */
/* axis 0: per column, 1: per row, -1: everything. CF_STD is population std. */
cf_matrixd numReduce(const cf_matrixd *m, cf_reduce op, int axis);

#endif
