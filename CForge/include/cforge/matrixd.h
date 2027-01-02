#ifndef CFORGE_MATRIXD_H
#define CFORGE_MATRIXD_H

/* Double matrix. Indexes are 0-based. A failed result has arr == NULL.
   Call matrixDFree on every matrix you get back. */
typedef struct { double **arr; int rows, cols; } cf_matrixd;

int  matrixDInit(cf_matrixd *m, int rows, int cols); /* zero filled; 1 = ok */
void matrixDFree(cf_matrixd *m);
int  matrixDGet(const cf_matrixd *m, int row, int col, double *out);
int  matrixDSet(cf_matrixd *m, int row, int col, double value);
void matrixDPrint(const cf_matrixd *m);
void matrixDFill(cf_matrixd *m, double value);
void matrixDIdentity(cf_matrixd *m);
void matrixDArrange(cf_matrixd *m, double start, double end, double step);

cf_matrixd matrixDAdd(const cf_matrixd *a, const cf_matrixd *b);
cf_matrixd matrixDSub(const cf_matrixd *a, const cf_matrixd *b);
cf_matrixd matrixDMul(const cf_matrixd *a, const cf_matrixd *b);
cf_matrixd matrixDTranspose(const cf_matrixd *m);
cf_matrixd matrixDAdjoint(const cf_matrixd *m);
cf_matrixd matrixDInverse(const cf_matrixd *m);
double matrixDDeterminant(const cf_matrixd *m);      /* 0 if not square */
double matrixDTrace(const cf_matrixd *m);            /* 0 if not square */
int    matrixDRank(const cf_matrixd *m);             /* -1 on failure */

/* 2x2 or 3x3 with real eigenvalues only; otherwise arr == NULL.
   eigenvalues: 1 x n. eigenvectors: unit vectors in columns; a defective
   matrix repeats a column. */
cf_matrixd matrixDEigenvalues(const cf_matrixd *m);
cf_matrixd matrixDEigenvectors(const cf_matrixd *m);

#endif
