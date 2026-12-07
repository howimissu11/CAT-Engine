#ifndef MATRIX_H
#define MATRIX_H

#include <stdio.h>

#define MAX_ROWS 4
#define MAX_COLS 4
#define MAX_MATRICES 10
#define EPSILON_ORTHOGONAL 1e-3  /* threshold for orthogonality check */

typedef struct {
    int rows;
    int cols;
    double data[MAX_ROWS][MAX_COLS];
} Matrix;

/* container */
extern int matrix_count;
extern Matrix matrices[MAX_MATRICES];

/* creation / io */
void createMatrix(Matrix *m);
void printMatrix(const Matrix *m);
int add_matrix_to_store(const Matrix *m); /* returns index or -1 */
int save_matrix_to_file(const char *filename, int idx);
int load_matrix_from_file(const char *filename); /* returns index on success or -1 */

/* basic ops */
int addMatrices(const Matrix *a, const Matrix *b, Matrix *out);
int subtractMatrices(const Matrix *a, const Matrix *b, Matrix *out);
int multiplyMatrices(const Matrix *a, const Matrix *b, Matrix *out);
int transposeMatrix(const Matrix *src, Matrix *out);
int determinant(const Matrix *m, double *out_det); /* supports up to MAX_ROWS */
int inverseMatrix(const Matrix *m, Matrix *out);   /* Gauss-Jordan */

/* helper */
int multiplyTranspose_AAt(const Matrix *a, Matrix *out); /* computes A^T * A */
int multiplyTranspose_AtB(const Matrix *a, const Matrix *b, Matrix *out); /* A^T * B */

/* identification */
void identify_properties_text(const Matrix *m, char *buf, size_t buflen);

#endif
