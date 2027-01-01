#ifndef CFORGE_MATRIXD_H
#define CFORGE_MATRIXD_H

/* Double matrix. Indexes are 0-based. A failed result has arr == NULL.
   Call cfMatrixDFree on every matrix you get back. */
typedef struct { double **arr; int rows, cols; } cf_matrixd;

int  cfMatrixDInit(cf_matrixd *m, int rows, int cols); /* zero filled; 1 = ok */
void cfMatrixDFree(cf_matrixd *m);
int  cfMatrixDGet(const cf_matrixd *m, int row, int col, double *out);
int  cfMatrixDSet(cf_matrixd *m, int row, int col, double value);
void cfMatrixDPrint(const cf_matrixd *m);
void cfMatrixDFill(cf_matrixd *m, double value);
void cfMatrixDIdentity(cf_matrixd *m);
void cfMatrixDArrange(cf_matrixd *m, double start, double end, double step);

cf_matrixd cfMatrixDAdd(const cf_matrixd *a, const cf_matrixd *b);
cf_matrixd cfMatrixDSub(const cf_matrixd *a, const cf_matrixd *b);
cf_matrixd cfMatrixDMul(const cf_matrixd *a, const cf_matrixd *b);
cf_matrixd cfMatrixDTranspose(const cf_matrixd *m);
cf_matrixd cfMatrixDAdjoint(const cf_matrixd *m);
cf_matrixd cfMatrixDInverse(const cf_matrixd *m);
double cfMatrixDDeterminant(const cf_matrixd *m);      /* 0 if not square */
double cfMatrixDTrace(const cf_matrixd *m);            /* 0 if not square */
int    cfMatrixDRank(const cf_matrixd *m);             /* -1 on failure */

/* 2x2 or 3x3 with real eigenvalues only; otherwise arr == NULL.
   eigenvalues: 1 x n. eigenvectors: unit vectors in columns; a defective
   matrix repeats a column. */
cf_matrixd cfMatrixDEigenvalues(const cf_matrixd *m);
cf_matrixd cfMatrixDEigenvectors(const cf_matrixd *m);

#endif
