#ifndef Matric_h
#define Matric_h


#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int **arr;
    int rows;
    int cols;
} Matrix;

void init(Matrix *m, int r, int c);
int get(Matrix *m, int row, int col);
void set(Matrix *m, int row, int col, int val);
void read(Matrix *m, int row, int col);
void print(Matrix *m);
void freeMatrix(Matrix *m);

Matrix multiply(Matrix *A, Matrix *B);
Matrix add(Matrix *A, Matrix *B);
Matrix subtraction(Matrix *A, Matrix *B);

void Identity(Matrix *m, int row, int col);
void FillOnes(Matrix *m, int row, int col);
void FillZeros(Matrix *m, int row, int col);
void FillNum(Matrix *m, int row, int col, int num);
void arrange(Matrix *m, int start, int end, int increment);


int determinant(Matrix *m);
Matrix transpose(Matrix *m);
Matrix adjoint(Matrix *m);
Matrix inverse(Matrix *m);
int rank(Matrix *m);
int trace(Matrix *m);

#endif
