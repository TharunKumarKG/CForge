#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif


typedef struct {
    double **arr;
    int rows;
    int cols;
} MatrixD;

// Initialization
void initD(MatrixD *m, int r, int c) {
    (*m).rows = r;
    (*m).cols = c;
    (*m).arr = (double **)malloc(r * sizeof(double *));
    for (int i = 0; i < r; i++) {
        (*m).arr[i] = (double *)malloc(c * sizeof(double));
    }
}

void freeMatrixD(MatrixD *m) {
    for (int i = 0; i < (*m).rows; i++) {
        free((*m).arr[i]);
    }
    free((*m).arr);
}

// Accessors
double getD(MatrixD *m, int row, int col) {
    if (row < 0 || row >= (*m).rows || col < 0 || col >= (*m).cols) {
        printf("Invalid index!\n");
        return -1.0;
    }
    return (*m).arr[row][col];
}

void setD(MatrixD *m, int row, int col, double val) {
    if (row < 0 || row >= (*m).rows || col < 0 || col >= (*m).cols) {
        printf("Invalid index!\n");
        return;
    }
    (*m).arr[row][col] = val;
}

// I/O
void printD(MatrixD *m) {
    for (int i = 0; i < (*m).rows; i++) {
        for (int j = 0; j < (*m).cols; j++) {
            printf("%.2f ", (*m).arr[i][j]);
        }
        printf("\n");
    }
}

// Arithmetic
MatrixD addD(MatrixD *A, MatrixD *B) {
    MatrixD result;
    if ((*A).rows != (*B).rows || (*A).cols != (*B).cols) {
        printf("Matrix addition not possible!\n");
        result.arr = NULL;
        result.rows = result.cols = 0;
        return result;
    }
    initD(&result, (*A).rows, (*A).cols);
    for (int i = 0; i < (*A).rows; i++)
        for (int j = 0; j < (*A).cols; j++)
            result.arr[i][j] = (*A).arr[i][j] + (*B).arr[i][j];
    return result;
}

MatrixD subtractionD(MatrixD *A, MatrixD *B) {
    MatrixD result;
    if ((*A).rows != (*B).rows || (*A).cols != (*B).cols) {
        printf("Matrix subtraction not possible!\n");
        result.arr = NULL;
        result.rows = result.cols = 0;
        return result;
    }
    initD(&result, (*A).rows, (*A).cols);
    for (int i = 0; i < (*A).rows; i++)
        for (int j = 0; j < (*A).cols; j++)
            result.arr[i][j] = (*A).arr[i][j] - (*B).arr[i][j];
    return result;
}

MatrixD multiplyD(MatrixD *A, MatrixD *B) {
    MatrixD result;
    if ((*A).cols != (*B).rows) {
        printf("Matrix multiplication not possible!\n");
        result.arr = NULL;
        result.rows = result.cols = 0;
        return result;
    }
    initD(&result, (*A).rows, (*B).cols);
    for (int i = 0; i < (*A).rows; i++) {
        for (int j = 0; j < (*B).cols; j++) {
            result.arr[i][j] = 0.0;
            for (int k = 0; k < (*A).cols; k++)
                result.arr[i][j] += (*A).arr[i][k] * (*B).arr[k][j];
        }
    }
    return result;
}

// Utility
MatrixD transposeD(MatrixD *m) {
    MatrixD result;
    initD(&result, (*m).cols, (*m).rows);
    for (int i = 0; i < (*m).rows; i++)
        for (int j = 0; j < (*m).cols; j++)
            result.arr[j][i] = (*m).arr[i][j];
    return result;
}

double determinantD(MatrixD *m) {
    if ((*m).rows != (*m).cols) {
        printf("Determinant only for square matrices!\n");
        return 0.0;
    }
    int n = (*m).rows;
    if (n == 1) return (*m).arr[0][0];
    if (n == 2) return (*m).arr[0][0]*(*m).arr[1][1] - (*m).arr[0][1]*(*m).arr[1][0];

    double det = 0.0;
    for (int col = 0; col < n; col++) {
        MatrixD sub;
        initD(&sub, n-1, n-1);
        for (int i = 1; i < n; i++) {
            int subCol = 0;
            for (int j = 0; j < n; j++) {
                if (j == col) continue;
                sub.arr[i-1][subCol++] = (*m).arr[i][j];
            }
        }
        double sign = (col % 2 == 0) ? 1.0 : -1.0;
        det += sign * (*m).arr[0][col] * determinantD(&sub);
        freeMatrixD(&sub);
    }
    return det;
}

MatrixD adjointD(MatrixD *m) {
    int n = (*m).rows;
    MatrixD adj;
    initD(&adj, n, n);
    if (n == 1) { adj.arr[0][0] = 1.0; return adj; }
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            MatrixD sub;
            initD(&sub, n-1, n-1);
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
            double sign = ((i+j)%2==0)?1.0:-1.0;
            double cof = sign * determinantD(&sub);
            adj.arr[j][i] = cof;
            freeMatrixD(&sub);
        }
    }
    return adj;
}

MatrixD inverseD(MatrixD *m) {
    int n = (*m).rows;
    double det = determinantD(m);
    if (det == 0.0) {
        printf("Inverse does not exist (det=0).\n");
        MatrixD empty = {NULL,0,0};
        return empty;
    }
    MatrixD adj = adjointD(m);
    MatrixD inv;
    initD(&inv, n, n);
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            inv.arr[i][j] = adj.arr[i][j] / det;
    freeMatrixD(&adj);
    return inv;
}

int rankD(MatrixD *m) {
    int r = (*m).rows, c = (*m).cols;
    int rank = c;
    double **temp = (double **)malloc(r * sizeof(double *));
    for (int i = 0; i < r; i++) {
        temp[i] = (double *)malloc(c * sizeof(double));
        for (int j = 0; j < c; j++)
            temp[i][j] = (*m).arr[i][j];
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
    for (int i = 0; i < r; i++) {
        free(temp[i]);
    }
    free(temp);

    return rank;
}
	


// Trace of a square matrix
double traceD(MatrixD *m) {
    if ((*m).rows != (*m).cols) {
        printf("Trace is only defined for square matrices!\n");
        return 0.0;
    }
    double sum = 0.0;
    for (int i = 0; i < (*m).rows; i++) {
        sum += (*m).arr[i][i];
    }
    return sum;
}

// Fillers

// Identity matrix
void IdentityD(MatrixD *m, int row, int col) {
    for (int i = 0; i < row; i++) {
        for (int j = 0; j < col; j++) {
            if (i == j) {
                (*m).arr[i][j] = 1.0;
            } else {
                (*m).arr[i][j] = 0.0;
            }
        }
    }
}

// Fill with ones
void FillOnesD(MatrixD *m, int row, int col) {
    for (int i = 0; i < row; i++) {
        for (int j = 0; j < col; j++) {
            (*m).arr[i][j] = 1.0;
        }
    }
}

// Fill with a given number
void FillNumD(MatrixD *m, int row, int col, double num) {
    for (int i = 0; i < row; i++) {
        for (int j = 0; j < col; j++) {
            (*m).arr[i][j] = num;
        }
    }
}

// Arrange values in sequence
void arrangeD(MatrixD *m, double start, double end, double increment) {
    double val = start;
    for (int i = 0; i < (*m).rows; i++) {
        for (int j = 0; j < (*m).cols; j++) {
            if (val > end) return;
            (*m).arr[i][j] = val;
            val += increment;
        }
    }
}

// Return eigenvalues of a 2x2 matrix as a 1x2 MatrixD
MatrixD eigval2(MatrixD *m) {
    MatrixD result;
    if ((*m).rows != 2 || (*m).cols != 2) {
        printf("Eigenvalue function only supports 2x2 matrices!\n");
        result.arr = NULL;
        result.rows = result.cols = 0;
        return result;
    }

    double trace = (*m).arr[0][0] + (*m).arr[1][1];
    double det   = (*m).arr[0][0] * (*m).arr[1][1] - (*m).arr[0][1] * (*m).arr[1][0];
    double discriminant = trace * trace - 4 * det;

    initD(&result, 1, 2);  // 1x2 matrix

    if (discriminant >= 0) {
        result.arr[0][0] = (trace + sqrt(discriminant)) / 2.0;
        result.arr[0][1] = (trace - sqrt(discriminant)) / 2.0;
    } else {
        // Complex eigenvalues: store real part only
        printf("Matrix has complex eigenvalues.\n");
        result.arr[0][0] = trace / 2.0;
        result.arr[0][1] = trace / 2.0;
    }

    return result;
}

MatrixD eigval3(MatrixD *m) {
    MatrixD result;
    if ((*m).rows != 3 || (*m).cols != 3) {
        printf("Eigenvalue function only supports 3x3 matrices!\n");
        result.arr = NULL;
        result.rows = result.cols = 0;
        return result;
    }

    double a = (*m).arr[0][0], b = (*m).arr[0][1], c = (*m).arr[0][2];
    double d = (*m).arr[1][0], e = (*m).arr[1][1], f = (*m).arr[1][2];
    double g = (*m).arr[2][0], h = (*m).arr[2][1], i = (*m).arr[2][2];

    // Characteristic polynomial coefficients
    double trace = a + e + i;
    double p = a*e + e*i + i*a - b*d - f*h - c*g;
    double det = a*(e*i - f*h) - b*(d*i - f*g) + c*(d*h - e*g);

    // Cubic: λ^3 - trace*λ^2 + p*λ - det = 0
    double A = -trace;
    double B = p;
    double C = -det;

    // Depressed cubic substitution
    double Q = (3*B - A*A) / 9.0;
    double R = (9*A*B - 27*C - 2*A*A*A) / 54.0;
    double D = Q*Q*Q + R*R;  // discriminant

    initD(&result, 1, 3);

    if (D >= 0) {
        // One real root and two complex
        double S = cbrt(R + sqrt(D));
        double T = cbrt(R - sqrt(D));
        result.arr[0][0] = -A/3.0 + (S + T);
        result.arr[0][1] = -A/3.0 - (S + T)/2.0; // real part
        result.arr[0][2] = result.arr[0][1];     // duplicate real part
        printf("Matrix has complex eigenvalues (only real parts shown).\n");
    } else {
        // Three real roots
        double theta = acos(R / sqrt(-Q*Q*Q));
        result.arr[0][0] = 2 * sqrt(-Q) * cos(theta/3.0) - A/3.0;
        result.arr[0][1] = 2 * sqrt(-Q) * cos((theta+2*M_PI)/3.0) - A/3.0;
        result.arr[0][2] = 2 * sqrt(-Q) * cos((theta+4*M_PI)/3.0) - A/3.0;
    }

    return result;
}


// Eigenvectors of a 2x2 matrix (columns are eigenvectors)
MatrixD eigvec2(MatrixD *m) {
    MatrixD eigvals = eigval2(m); // 1x2 matrix of eigenvalues
    MatrixD result;
    initD(&result, 2, 2); // 2x2 matrix

    for (int k = 0; k < 2; k++) {
        double lambda = eigvals.arr[0][k];
        double a = (*m).arr[0][0] - lambda;
        double b = (*m).arr[0][1];
        double c = (*m).arr[1][0];
        double d = (*m).arr[1][1] - lambda;

        double v1, v2;
        if (fabs(a) > fabs(b)) {
            v1 = -d;
            v2 = c;
        } else {
            v1 = -b;
            v2 = a;
        }

        result.arr[0][k] = v1;
        result.arr[1][k] = v2;
    }

    freeMatrixD(&eigvals);
    return result;
}

// Eigenvectors of a 3x3 matrix (columns are eigenvectors)
MatrixD eigvec3(MatrixD *m) {
    MatrixD eigvals = eigval3(m); // 1x3 matrix of eigenvalues
    MatrixD result;
    initD(&result, 3, 3); // 3x3 matrix

    for (int k = 0; k < 3; k++) {
        double lambda = eigvals.arr[0][k];

        // Build (A - λI)
        MatrixD temp;
        initD(&temp, 3, 3);
        for (int i = 0; i < 3; i++)
            for (int j = 0; j < 3; j++)
                temp.arr[i][j] = (*m).arr[i][j] - (i == j ? lambda : 0.0);

        // Take cross product of first two rows
        double x1 = temp.arr[0][0], y1 = temp.arr[0][1], z1 = temp.arr[0][2];
        double x2 = temp.arr[1][0], y2 = temp.arr[1][1], z2 = temp.arr[1][2];

        result.arr[0][k] = y1*z2 - z1*y2;
        result.arr[1][k] = z1*x2 - x1*z2;
        result.arr[2][k] = x1*y2 - y1*x2;

        freeMatrixD(&temp);
    }

    freeMatrixD(&eigvals);
    return result;
}
