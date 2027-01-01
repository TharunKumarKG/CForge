#ifndef CFORGE_MATRIX_H
#define CFORGE_MATRIX_H

#include "cforge/matrixd.h"

/* Integer matrix. Indexes are 0-based. A failed result has arr == NULL.
   Call cfMatrixFree on every matrix you get back. */
typedef struct { int **arr; int rows, cols; } cf_matrix;

int  cfMatrixInit(cf_matrix *m, int rows, int cols); /* zero filled; 1 = ok */
void cfMatrixFree(cf_matrix *m);
int  cfMatrixGet(const cf_matrix *m, int row, int col, int *out);
int  cfMatrixSet(cf_matrix *m, int row, int col, int value);
int  cfMatrixRead(cf_matrix *m);                     /* from stdin; 1 = ok */
void cfMatrixPrint(const cf_matrix *m);
void cfMatrixFill(cf_matrix *m, int value);
void cfMatrixIdentity(cf_matrix *m);
void cfMatrixArrange(cf_matrix *m, int start, int end, int step);

cf_matrix cfMatrixAdd(const cf_matrix *a, const cf_matrix *b);
cf_matrix cfMatrixSub(const cf_matrix *a, const cf_matrix *b);
cf_matrix cfMatrixMul(const cf_matrix *a, const cf_matrix *b);
cf_matrix cfMatrixTranspose(const cf_matrix *m);
cf_matrix cfMatrixAdjoint(const cf_matrix *m);
cf_matrixd cfMatrixInverse(const cf_matrix *m);
long long cfMatrixDeterminant(const cf_matrix *m);   /* 0 if not square */
long long cfMatrixTrace(const cf_matrix *m);         /* 0 if not square */
int  cfMatrixRank(const cf_matrix *m);               /* -1 on failure */

#endif
