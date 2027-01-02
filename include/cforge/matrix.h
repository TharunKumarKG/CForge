#ifndef CFORGE_MATRIX_H
#define CFORGE_MATRIX_H

#include "cforge/matrixd.h"

/* Integer matrix. Indexes are 0-based. A failed result has arr == NULL.
   Call matrixFree on every matrix you get back. */
typedef struct { int **arr; int rows, cols; } cf_matrix;

int  matrixInit(cf_matrix *m, int rows, int cols); /* zero filled; 1 = ok */
void matrixFree(cf_matrix *m);
int  matrixGet(const cf_matrix *m, int row, int col, int *out);
int  matrixSet(cf_matrix *m, int row, int col, int value);
int  matrixRead(cf_matrix *m);                     /* from stdin; 1 = ok */
void matrixPrint(const cf_matrix *m);
void matrixFill(cf_matrix *m, int value);
void matrixIdentity(cf_matrix *m);
void matrixArrange(cf_matrix *m, int start, int end, int step);

cf_matrix matrixAdd(const cf_matrix *a, const cf_matrix *b);
cf_matrix matrixSub(const cf_matrix *a, const cf_matrix *b);
cf_matrix matrixMul(const cf_matrix *a, const cf_matrix *b);
cf_matrix matrixTranspose(const cf_matrix *m);
cf_matrix matrixAdjoint(const cf_matrix *m);
cf_matrixd matrixInverse(const cf_matrix *m);
long long matrixDeterminant(const cf_matrix *m);   /* 0 if not square */
long long matrixTrace(const cf_matrix *m);         /* 0 if not square */
int  matrixRank(const cf_matrix *m);               /* -1 on failure */

#endif
