#ifndef MatrixD_H
#define MatrixD_H

#include <math.h>
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

typedef struct {
    double **arr;
    int rows;
    int cols;
} MatrixD;

// Initialization and memory management
void initD(MatrixD *m, int r, int c);
void freeMatrixD(MatrixD *m);

// Basic accessors
double getD(MatrixD *m, int row, int col);
void setD(MatrixD *m, int row, int col, double val);

// I/O
void printD(MatrixD *m);

// Arithmetic operations
MatrixD addD(MatrixD *A, MatrixD *B);
MatrixD subtractionD(MatrixD *A, MatrixD *B);
MatrixD multiplyD(MatrixD *A, MatrixD *B);

// Utility functions (optional extensions)
MatrixD transposeD(MatrixD *m);
MatrixD adjointD(MatrixD *m);
MatrixD inverseD(MatrixD *m);
double determinantD(MatrixD *m);
int rankD(MatrixD *m);
double traceD(MatrixD *m);

// Fillers
void IdentityD(MatrixD *m, int row, int col);
void FillOnesD(MatrixD *m, int row, int col);
void FillNumD(MatrixD *m, int row, int col, double num);
void arrangeD(MatrixD *m, double start, double end, double increment);

MatrixD eigval2(MatrixD *m);
MatrixD eigval3(MatrixD *m);
MatrixD eigvec2(MatrixD *m);
MatrixD eigvec3(MatrixD *m);


#endif // MATRIXD_H
