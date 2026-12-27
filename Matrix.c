#include <stdio.h>
#include <stdlib.h>

#include "Matrix.h"

typedef struct {
    int **arr;
    int rows;
    int cols;
} Matrix;

void init(Matrix *m, int r, int c) {
    (*m).rows = r;
    (*m).cols = c;
    (*m).arr = (int **)malloc(r * sizeof(int *));
    for (int i = 0; i < r; i++) {
        (*m).arr[i] = (int *)malloc(c * sizeof(int));
    }
}

int get(Matrix *m, int row, int col) {
    if (row < 0 || row > (*m).rows || col < 0 || col > (*m).cols) {
        printf("Invalid index!\n");
        return -1;
    }
    return (*m).arr[row-1][col-1];
}

void set(Matrix *m, int row, int col, int val) {
    if (row < 0 || row >= (*m).rows || col < 0 || col >= (*m).cols) {
        printf("Invalid index!\n");
        return;
    }
    (*m).arr[row][col] = val;
}

void read(Matrix *m, int row , int col) {
    printf("Enter elements of the matrix:\n");
    for (int i = 0; i < row; i++) {
        for (int j = 0; j < col; j++) {
            int val;
            printf("Element [%d][%d]: ", i+1, j+1);
            scanf("%d", &val);
            set(m, i, j, val);
        }
    }
}

void print(Matrix *m) {
    for (int i = 0; i < (*m).rows; i++) {
        for (int j = 0; j < (*m).cols; j++) {
            printf("%d ", (*m).arr[i][j]);
        }
        printf("\n");
    }
}


Matrix add(Matrix *A, Matrix *B) {
    Matrix result;
    if ((*A).rows != (*B).rows || (*A).cols != (*B).cols) {
        printf("Matrix addition not possible!\n");
        result.arr = NULL;
        result.rows = result.cols = 0;
        return result;
    }

    init(&result, (*A).rows, (*A).cols);

    for (int i = 0; i < (*A).rows; i++) {
        for (int j = 0; j < (*A).cols; j++) {
            result.arr[i][j] = (*A).arr[i][j] + (*B).arr[i][j];
        }
    }
    return result;
}

Matrix subtraction(Matrix *A, Matrix *B) {
    Matrix result;
    if ((*A).rows != (*B).rows || (*A).cols != (*B).cols) {
        printf("Matrix subtraction not possible!\n");
        result.arr = NULL;
        result.rows = result.cols = 0;
        return result;
    }

    init(&result, (*A).rows, (*A).cols);

    for (int i = 0; i < (*A).rows; i++) {
        for (int j = 0; j < (*A).cols; j++) {
            result.arr[i][j] = (*A).arr[i][j] - (*B).arr[i][j];
        }
    }
    return result;
}

Matrix multiply(Matrix *A, Matrix *B) {
    Matrix result;
    if ((*A).cols != (*B).rows) {
        printf("Matrix multiplication not possible!\n");
        result.arr = NULL;
        result.rows = result.cols = 0;
        return result;
    }

    init(&result, (*A).rows, (*B).cols);

    for (int i = 0; i < (*A).rows; i++) {
        for (int j = 0; j < (*B).cols; j++) {
            result.arr[i][j] = 0;
            for (int k = 0; k < (*A).cols; k++) {
                result.arr[i][j] += (*A).arr[i][k] * (*B).arr[k][j];
            }
        }
    }
    return result;
}

void freeMatrix(Matrix *m) {
    for (int i = 0; i < (*m).rows; i++) {
        free((*m).arr[i]);
    }
    free((*m).arr);
}

void Identity(Matrix *m, int row , int col) {
    for (int i = 0; i < row; i++) {
        for (int j = 0; j < col; j++) {
			if ( i == j ){
				set(m, i, j, 1);
			}else{
				set(m, i, j, 0);
			}
		}
    }
}

void FillOnes(Matrix *m, int row , int col) {
    for (int i = 0; i < row; i++) {
        for (int j = 0; j < col; j++) {
			set(m, i, j, 1);
		}
    }
}


void FillNum(Matrix *m, int row , int col,int num) {
    for (int i = 0; i < row; i++) {
        for (int j = 0; j < col; j++) {
			set(m, i, j, num);
		}
    }
}

int determinant(Matrix *m) {
    if ((*m).rows != (*m).cols) {
        printf("Determinant is only defined for square matrices!\n");
        return 0;
    }

    int n = (*m).rows;

    if (n == 1) return (*m).arr[0][0];
    if (n == 2) return (*m).arr[0][0] * (*m).arr[1][1] - (*m).arr[0][1] * (*m).arr[1][0];

    int det = 0;
    for (int col = 0; col < n; col++) {
        Matrix sub;
        init(&sub, n - 1, n - 1);  
       
        for (int i = 1; i < n; i++) {
            int subCol = 0;
            for (int j = 0; j < n; j++) {
                if (j == col) continue;
                sub.arr[i - 1][subCol++] = (*m).arr[i][j];
            }
        }

        int sign = (col % 2 == 0) ? 1 : -1;
        det += sign * (*m).arr[0][col] * determinant(&sub);

        freeMatrix(&sub);  
    }

    return det;  
}

Matrix transpose(Matrix *m) {
    Matrix result;
    init(&result, (*m).cols, (*m).rows);

    for (int i = 0; i < (*m).rows; i++) {
        for (int j = 0; j < (*m).cols; j++) {
            result.arr[j][i] = (*m).arr[i][j];
        }
    }
    return result;
}

Matrix adjoint(Matrix *m) {
    int n = (*m).rows;
    Matrix adj;
    init(&adj, n, n);  // use init

    if (n == 1) {
        adj.arr[0][0] = 1;
        return adj;
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            Matrix sub;
            init(&sub, n-1, n-1);  // use init

            int rsub = 0;
            for (int r = 0; r < n; r++) {
                if (r == i) continue;
                int csub = 0;
                for (int c = 0; c < n; c++) {
                    if (c == j) continue;
                    sub.arr[rsub][csub++] = (*m).arr[r][c];
                }
                rsub++;
            }

            int sign = ((i+j)%2==0)?1:-1;
            int cof = sign * determinant(&sub);
            adj.arr[j][i] = cof; 

            freeMatrix(&sub);
        }
    }
    return adj;
}


Matrix inverse(Matrix *m) {
    int n = (*m).rows;
    int det = determinant(m);
    if (det == 0) {
        printf("Inverse does not exist (determinant = 0).\n");
        Matrix empty = {NULL,0,0};
        return empty;
    }

    Matrix adj = adjoint(m);
    Matrix inv;
    init(&inv, n, n);  // use init

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            inv.arr[i][j] = adj.arr[i][j] / det;  // integer division
        }
    }

    freeMatrix(&adj);
    return inv;
}


int rank(Matrix *m) {
    int r = (*m).rows;
    int c = (*m).cols;
    int rank = c;

    double **temp = (double **)malloc(r * sizeof(double *));
    for (int i = 0; i < r; i++) {
        temp[i] = (double *)malloc(c * sizeof(double));
        for (int j = 0; j < c; j++) {
            temp[i][j] = (*m).arr[i][j];
        }
    }

    for (int row = 0; row < rank; row++) {
        if (temp[row][row]) {
            for (int col = 0; col < r; col++) {
                if (col != row) {
                    double mult = temp[col][row] / temp[row][row];
                    for (int i = 0; i < rank; i++)
                        temp[col][i] -= mult * temp[row][i];
                }
            }
        } else {
            int reduce = 1;
            for (int i = row+1; i < r; i++) {
                if (temp[i][row]) {
                    double *tmp = temp[row];
                    temp[row] = temp[i];
                    temp[i] = tmp;
                    reduce = 0;
                    break;
                }
            }
            if (reduce) {
                rank--;
                for (int i = 0; i < r; i++)
                    temp[i][row] = temp[i][rank];
            }
            row--;
        }
    }

    for (int i = 0; i < r; i++) free(temp[i]);
    free(temp);

    return rank;
}

int trace(Matrix *m) {
    if ((*m).rows != (*m).cols) {
        printf("Trace is only defined for square matrices!\n");
        return 0;
    }

    int sum = 0;
    for (int i = 0; i < (*m).rows; i++) {
        sum += (*m).arr[i][i];
    }
    return sum;
}

void arrange(Matrix *m, int start, int end, int increment) {
    int val = start;
    for (int i = 0; i < (*m).rows; i++) {
        for (int j = 0; j < (*m).cols; j++) {
            if (val > end) return;
            (*m).arr[i][j] = val;
            val += increment;
        }
    }
}

   


