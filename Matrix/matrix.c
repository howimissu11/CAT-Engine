#include "matrix.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

/* container storage */
int matrix_count = 0;
Matrix matrices[MAX_MATRICES];

/* -------------------------
   Utility / IO helpers
   ------------------------- */

static void zero_matrix(Matrix *m, int r, int c) {
    m->rows = r; m->cols = c;
    for (int i=0;i<r;i++) for (int j=0;j<c;j++) m->data[i][j] = 0.0;
}

void createMatrix(Matrix *m) {
    int r = 0, c = 0;
    char buf[128];
    printf("Rows (1-%d): ", MAX_ROWS);
    if (!fgets(buf, sizeof(buf), stdin)) return;
    r = (int)strtol(buf, NULL, 10);
    printf("Cols (1-%d): ", MAX_COLS);
    if (!fgets(buf, sizeof(buf), stdin)) return;
    c = (int)strtol(buf, NULL, 10);

    if (r < 1) r = 1;
    if (r > MAX_ROWS) r = MAX_ROWS;
    if (c < 1) c = 1;
    if (c > MAX_COLS) c = MAX_COLS;

    zero_matrix(m, r, c);

    for (int i=0;i<r;i++) {
        for (int j=0;j<c;j++) {
            printf("Enter element [%d][%d]: ", i, j);
            if (!fgets(buf, sizeof(buf), stdin)) return;
            m->data[i][j] = strtod(buf, NULL);
        }
    }
    printf("Matrix %dx%d created.\n", r, c);
}

void printMatrix(const Matrix *m) {
    if (!m) return;
    printf("Matrix %dx%d:\n", m->rows, m->cols);
    for (int i=0;i<m->rows;i++) {
        for (int j=0;j<m->cols;j++) {
            printf("%10.4f ", m->data[i][j]);
        }
        printf("\n");
    }
}

/* add matrix to storage */
int add_matrix_to_store(const Matrix *m) {
    if (matrix_count >= MAX_MATRICES) return -1;
    matrices[matrix_count] = *m;
    return matrix_count++;
}

/* -------------------------
   File loading/saving
   Accepts two formats:
   1) first line "r c" or "r,c" then r lines of numeric elements
   2) plain csv grid of numbers (rows x cols inferred)
   ------------------------- */


int save_matrix_to_file(const char *filename, int idx) {
    if (idx < 0 || idx >= matrix_count) return -1;
    FILE *f = fopen(filename, "w");
    if (!f) return -1;
    Matrix *m = &matrices[idx];
    fprintf(f, "%d %d\n", m->rows, m->cols);
    for (int i=0;i<m->rows;i++) {
        for (int j=0;j<m->cols;j++) {
            if (j) fprintf(f, ",");
            fprintf(f, "%.8g", m->data[i][j]);
        }
        fprintf(f, "\n");
    }
    fclose(f);
    return 0;
}

static int parse_line_to_doubles(const char *line, double *out, int maxcols) {
    char tmp[512];
    strncpy(tmp, line, sizeof(tmp)-1);
    tmp[sizeof(tmp)-1] = 0;
    char *p = tmp;
    int count = 0;
    while (*p && count < maxcols) {
        /* skip leading spaces */
        while (*p && (isspace((unsigned char)*p) || *p == ',')) p++;
        if (!*p) break;
        char *end;
        double v = strtod(p, &end);
        if (p == end) break;
        out[count++] = v;
        p = end;
    }
    return count;
}

int load_matrix_from_file(const char *filename) {
    FILE *f = fopen(filename, "r");
    if (!f) return -1;
    char line[512];

    /* read all lines into memory */
    char *lines[64];
    int linec = 0;
    while (fgets(line, sizeof(line), f) && linec < 64) {
        lines[linec] = strdup(line);
        linec++;
    }
    fclose(f);
    if (linec == 0) return -1;

    /* try first line for dims "r c" or "r,c" */
    int r = 0, c = 0;
    {
        char firstcopy[256];
        strncpy(firstcopy, lines[0], sizeof(firstcopy)-1);
        firstcopy[sizeof(firstcopy)-1]=0;
        char *t = firstcopy;
        /* replace comma with space to parse both */
        for (char *p=t; *p; ++p) if (*p==',') *p = ' ';
        if (sscanf(t, "%d %d", &r, &c) == 2) {
            /* dims provided; ensure we have enough lines after */
            if (linec < 1 + r) {
                /* fallback to csv detection */
                r = 0; c = 0;
            } else {
                Matrix m;
                zero_matrix(&m, r, c);
                for (int i=0;i<r;i++) {
                    double rowvals[MAX_COLS];
                    int got = parse_line_to_doubles(lines[1+i], rowvals, MAX_COLS);
                    for (int j=0;j<c && j<got;j++) m.data[i][j] = rowvals[j];
                }
                int idx = add_matrix_to_store(&m);
                for (int i=0;i<linec;i++) free(lines[i]);
                return idx;
            }
        }
    }

    /* fallback: infer grid shape by tokenizing first non-empty line */
    int inferred_rows = linec;
    int inferred_cols = 0;
    for (int i=0;i<linec;i++) {
        double tmpvals[MAX_COLS];
        int got = parse_line_to_doubles(lines[i], tmpvals, MAX_COLS);
        if (got > inferred_cols) inferred_cols = got;
    }
    if (inferred_cols == 0) {
        for (int i=0;i<linec;i++) free(lines[i]);
        return -1;
    }
    /* clamp to MAX_ROWS/COLS */
    if (inferred_rows > MAX_ROWS) inferred_rows = MAX_ROWS;
    if (inferred_cols > MAX_COLS) inferred_cols = MAX_COLS;

    Matrix m;
    zero_matrix(&m, inferred_rows, inferred_cols);
    for (int i=0;i<inferred_rows;i++) {
        double rowvals[MAX_COLS];
        int got = parse_line_to_doubles(lines[i], rowvals, inferred_cols);
        for (int j=0;j<inferred_cols && j<got;j++) m.data[i][j] = rowvals[j];
    }
    int idx = add_matrix_to_store(&m);
    for (int i=0;i<linec;i++) free(lines[i]);
    return idx;
}

/* -------------------------
   Basic matrix ops
   ------------------------- */
int addMatrices(const Matrix *a, const Matrix *b, Matrix *out) {
    if (!a || !b) return -1;
    if (a->rows != b->rows || a->cols != b->cols) return -1;
    out->rows = a->rows; out->cols = a->cols;
    for (int i=0;i<a->rows;i++)
        for (int j=0;j<a->cols;j++)
            out->data[i][j] = a->data[i][j] + b->data[i][j];
    return 0;
}

int subtractMatrices(const Matrix *a, const Matrix *b, Matrix *out) {
    if (!a || !b) return -1;
    if (a->rows != b->rows || a->cols != b->cols) return -1;
    out->rows = a->rows; out->cols = a->cols;
    for (int i=0;i<a->rows;i++)
        for (int j=0;j<a->cols;j++)
            out->data[i][j] = a->data[i][j] - b->data[i][j];
    return 0;
}

int multiplyMatrices(const Matrix *a, const Matrix *b, Matrix *out) {
    if (!a || !b) return -1;
    if (a->cols != b->rows) return -1;
    out->rows = a->rows; out->cols = b->cols;
    zero_matrix(out, out->rows, out->cols);
    for (int i=0;i<a->rows;i++){
        for (int j=0;j<b->cols;j++){
            double sum = 0.0;
            for (int k=0;k<a->cols;k++){
                sum += a->data[i][k] * b->data[k][j];
            }
            out->data[i][j] = sum;
        }
    }
    return 0;
}

int transposeMatrix(const Matrix *src, Matrix *out) {
    if (!src) return -1;
    out->rows = src->cols; out->cols = src->rows;
    zero_matrix(out, out->rows, out->cols);
    for (int i=0;i<src->rows;i++)
        for (int j=0;j<src->cols;j++)
            out->data[j][i] = src->data[i][j];
    return 0;
}

/* determinant via recursive cofactor expansion (acceptable for small sizes) */
static double det_recursive(const Matrix *m) {
    int n = m->rows;
    if (n == 1) return m->data[0][0];
    if (n == 2) return m->data[0][0]*m->data[1][1] - m->data[0][1]*m->data[1][0];
    double det = 0.0;
    Matrix sub;
    for (int col=0; col<n; col++) {
        zero_matrix(&sub, n-1, n-1);
        for (int i=1;i<n;i++) {
            int subi = i-1;
            int subj = 0;
            for (int j=0;j<n;j++) if (j!=col) {
                sub.data[subi][subj++] = m->data[i][j];
            }
        }
        double cofactor = ((col % 2)==0 ? 1.0 : -1.0) * m->data[0][col] * det_recursive(&sub);
        det += cofactor;
    }
    return det;
}

int determinant(const Matrix *m, double *out_det) {
    if (!m || m->rows != m->cols) return -1;
    *out_det = det_recursive(m);
    return 0;
}

/* Gauss-Jordan with partial pivoting for inverse.
   We operate on a temporary augmented matrix of size n x 2n.
*/
int inverseMatrix(const Matrix *m, Matrix *out) {
    if (!m || m->rows != m->cols) return -1;
    int n = m->rows;
    double aug[2*MAX_ROWS][2*MAX_COLS];
    /* build augmented matrix [A | I] */
    for (int i=0;i<n;i++) {
        for (int j=0;j<n;j++) aug[i][j] = m->data[i][j];
        for (int j=0;j<n;j++) aug[i][n+j] = (i==j) ? 1.0 : 0.0;
    }
    /* Gauss-Jordan */
    for (int col=0; col<n; col++) {
        /* partial pivot */
        int pivot = col;
        double maxv = fabs(aug[col][col]);
        for (int r=col+1; r<n; r++) {
            double v = fabs(aug[r][col]);
            if (v > maxv) { maxv = v; pivot = r; }
        }
        if (fabs(aug[pivot][col]) < 1e-12) return -1; /* singular */
        if (pivot != col) {
            for (int j=0;j<2*n;j++) {
                double tmp = aug[col][j]; aug[col][j] = aug[pivot][j]; aug[pivot][j] = tmp;
            }
        }
        /* normalize pivot row */
        double diag = aug[col][col];
        for (int j=0;j<2*n;j++) aug[col][j] /= diag;
        /* eliminate other rows */
        for (int r=0; r<n; r++) {
            if (r==col) continue;
            double factor = aug[r][col];
            if (factor == 0.0) continue;
            for (int j=0;j<2*n;j++) aug[r][j] -= factor * aug[col][j];
        }
    }
    /* extract inverse */
    zero_matrix(out, n, n);
    for (int i=0;i<n;i++)
        for (int j=0;j<n;j++)
            out->data[i][j] = aug[i][n+j];
    return 0;
}

/* Multiply-Transpose helpers */
int multiplyTranspose_AAt(const Matrix *a, Matrix *out) {
    Matrix t;
    if (transposeMatrix(a, &t) != 0) return -1;
    return multiplyMatrices(&t, a, out);
}
int multiplyTranspose_AtB(const Matrix *a, const Matrix *b, Matrix *out) {
    Matrix t;
    if (transposeMatrix(a, &t) != 0) return -1;
    return multiplyMatrices(&t, b, out);
}

/* -------------------------
   Identification functions
   ------------------------- */

static int is_zero(const Matrix *m) {
    for (int i=0;i<m->rows;i++) for (int j=0;j<m->cols;j++) if (fabs(m->data[i][j]) > 1e-12) return 0;
    return 1;
}
static int is_identity(const Matrix *m) {
    if (m->rows != m->cols) return 0;
    for (int i=0;i<m->rows;i++) for (int j=0;j<m->cols;j++) {
        double expect = (i==j) ? 1.0 : 0.0;
        if (fabs(m->data[i][j] - expect) > 1e-8) return 0;
    }
    return 1;
}
static int is_diagonal(const Matrix *m) {
    if (m->rows != m->cols) return 0;
    for (int i=0;i<m->rows;i++) for (int j=0;j<m->cols;j++)
        if (i!=j && fabs(m->data[i][j]) > 1e-12) return 0;
    return 1;
}
static int is_symmetric(const Matrix *m) {
    if (m->rows != m->cols) return 0;
    for (int i=0;i<m->rows;i++) for (int j=0;j<m->cols;j++)
        if (fabs(m->data[i][j] - m->data[j][i]) > 1e-8) return 0;
    return 1;
}
static int is_upper_triangular(const Matrix *m) {
    if (m->rows != m->cols) return 0;
    for (int i=1;i<m->rows;i++) for (int j=0;j<i;j++) if (fabs(m->data[i][j]) > 1e-12) return 0;
    return 1;
}
static int is_lower_triangular(const Matrix *m) {
    if (m->rows != m->cols) return 0;
    for (int i=0;i<m->rows;i++) for (int j=i+1;j<m->cols;j++) if (fabs(m->data[i][j]) > 1e-12) return 0;
    return 1;
}

static int is_orthogonal_approx(const Matrix *m) {
    if (m->rows != m->cols) return 0;
    Matrix RtR;
    if (multiplyTranspose_AAt(m, &RtR) != 0) return 0;
    /* compute Frobenius norm of (RtR - I) */
    double sum = 0.0;
    for (int i=0;i<RtR.rows;i++) for (int j=0;j<RtR.cols;j++) {
        double v = RtR.data[i][j] - ((i==j)?1.0:0.0);
        sum += v*v;
    }
    double fro = sqrt(sum);
    return (fro <= EPSILON_ORTHOGONAL) ? 1 : 0;
}

void identify_properties_text(const Matrix *m, char *buf, size_t buflen) {
    if (!m || !buf) return;
    char tmp[512];
    snprintf(tmp, sizeof(tmp),
        "Matrix properties:\n"
        "- Zero matrix: %s\n"
        "- Identity matrix: %s\n"
        "- Diagonal matrix: %s\n"
        "- Symmetric: %s\n"
        "- Upper triangular: %s\n"
        "- Lower triangular: %s\n"
        "- Orthogonal approx (A^T*A ~= I): %s\n",
        is_zero(m) ? "Yes" : "No",
        is_identity(m) ? "Yes" : "No",
        is_diagonal(m) ? "Yes" : "No",
        is_symmetric(m) ? "Yes" : "No",
        is_upper_triangular(m) ? "Yes" : "No",
        is_lower_triangular(m) ? "Yes" : "No",
        is_orthogonal_approx(m) ? "Yes" : "No"
    );
    /* copy to provided buffer */
    strncpy(buf, tmp, buflen-1);
    buf[buflen-1] = '\0';
}
