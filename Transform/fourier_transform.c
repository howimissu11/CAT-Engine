#define _POSIX_C_SOURCE 200112L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <complex.h>

#include "fourier_transform.h"
#include "cat.h"   /* show cat icon when FFT done */

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

/* --------- load signal from txt (1 or 2 columns) --------- */
int load_signal_from_txt(const char *filename, double **xr, double **xi) {
    FILE *f = fopen(filename, "r");
    if (!f) return -1;
    int cap = 1024;
    int n = 0;
    double *xr_b = malloc(cap * sizeof(double));
    double *xi_b = malloc(cap * sizeof(double));
    if(!xr_b || !xi_b){ if(f) fclose(f); free(xr_b); free(xi_b); return -1; }

    while (1) {
        double a=0.0, b=0.0;
        int items = fscanf(f, " %lf %lf", &a, &b);
        if (items == 2) {
            if (n >= cap) { cap *= 2; xr_b = realloc(xr_b, cap*sizeof(double)); xi_b = realloc(xi_b, cap*sizeof(double)); }
            xr_b[n] = a; xi_b[n] = b; n++;
        } else if (items == 1) {
            if (n >= cap) { cap *= 2; xr_b = realloc(xr_b, cap*sizeof(double)); xi_b = realloc(xi_b, cap*sizeof(double)); }
            xr_b[n] = a; xi_b[n] = 0.0; n++;
        } else {
            if (feof(f)) break;
            char line[512];
            if (!fgets(line, sizeof(line), f)) break;
        }
    }
    fclose(f);
    *xr = xr_b;
    *xi = xi_b;
    return n;
}

/* next power of two */
int next_pow2(int n) {
    int p = 1;
    while (p < n) p <<= 1;
    return p;
}

/* Window functions (in-place on real part) */
void apply_window(double *x, int N, const char *window_name) {
    if (!window_name || strcmp(window_name, "none") == 0) return;
    if (strcmp(window_name, "hann") == 0) {
        for (int i = 0; i < N; ++i) {
            double w = 0.5 * (1.0 - cos(2.0*M_PI*i/(N-1)));
            x[i] *= w;
        }
    } else if (strcmp(window_name, "hamming") == 0) {
        for (int i = 0; i < N; ++i) {
            double w = 0.54 - 0.46 * cos(2.0*M_PI*i/(N-1));
            x[i] *= w;
        }
    }
}

/* Bit reversal permutation */
static void bit_reverse_permute(double complex *buf, int N) {
    int j = 0;
    for (int i = 0; i < N; ++i) {
        if (i < j) {
            double complex tmp = buf[i]; buf[i] = buf[j]; buf[j] = tmp;
        }
        int m = N >> 1;
        while (m >= 1 && j >= m) { j -= m; m >>= 1; }
        j += m;
    }
}

/* Iterative Cooley-Tukey radix-2 FFT */
void fft_iterative(double complex *buf, int N, int inverse) {
    bit_reverse_permute(buf, N);
    for (int len = 2; len <= N; len <<= 1) {
        double ang = 2.0 * M_PI / (double)len * (inverse ? 1.0 : -1.0);
        double complex wlen = cos(ang) + I * sin(ang);
        for (int i = 0; i < N; i += len) {
            double complex w = 1.0 + 0.0*I;
            for (int j = 0; j < len/2; ++j) {
                double complex u = buf[i+j];
                double complex v = buf[i+j+len/2] * w;
                buf[i+j] = u + v;
                buf[i+j+len/2] = u - v;
                w *= wlen;
            }
        }
    }
    if (inverse) {
        for (int i = 0; i < N; ++i) buf[i] /= (double)N;
    }
}

/* compare double for qsort */
static int cmp_double(const void *a, const void *b) {
    double A = *(const double*)a, B = *(const double*)b;
    if (A < B) return -1;
    if (A > B) return 1;
    return 0;
}

/* ---------- Peak report writer (unchanged semantics) ---------- */
void save_peak_report(const char *filename, double complex *X, int N, double fs, int topK) {
    int half = N/2;
    double *mag = malloc(half * sizeof(double));
    if (!mag) return;
    for (int k=0;k<half;k++) mag[k] = cabs(X[k]);

    int K = (topK < half) ? topK : half;
    int *idx = malloc(K * sizeof(int));
    if (!idx) { free(mag); return; }
    for (int i=0;i<K;i++) idx[i] = -1;

    /* simple top-K */
    for (int k=0;k<half;k++) {
        double val = mag[k];
        for (int p=0;p<K;p++) {
            if (idx[p] == -1 || val > mag[idx[p]]) {
                for (int q=K-1; q>p; q--) idx[q] = idx[q-1];
                idx[p] = k;
                break;
            }
        }
    }

    double *mag_copy = malloc(half * sizeof(double));
    if (!mag_copy) { free(mag); free(idx); return; }
    memcpy(mag_copy, mag, half * sizeof(double));
    qsort(mag_copy, half, sizeof(double), cmp_double);
    double noise = (half%2==1) ? mag_copy[half/2] : 0.5*(mag_copy[half/2-1]+mag_copy[half/2]);

    FILE *fp = fopen(filename, "w");
    if (!fp) { free(mag); free(idx); free(mag_copy); return; }
    fprintf(fp, "Peak Report\n");
    fprintf(fp, "Noise estimate (median magnitude): %.6e\n\n", noise);
    fprintf(fp, "Top %d peaks (freq (Hz), magnitude):\n", K);
    for (int p=0;p<K;p++) {
        int k = idx[p];
        if (k < 0) continue;
        double freq = (double)k * fs / (double)N;
        fprintf(fp, "%d: %.6f Hz, %.6e\n", p+1, freq, mag[k]);
    }
    if (idx[0] >= 0) {
        double d = (double)idx[0] * fs / (double)N;
        fprintf(fp, "\nDominant frequency: %.6f Hz\n", d);
    }

    fclose(fp);
    free(mag); free(idx); free(mag_copy);
}

/* ---------- Simplified Spectrum summary (Top K only, user-facing) ---------- */
static void print_topk_summary(double complex *X, int N, double fs, int topK) {
    int half = N/2;
    double *mag = malloc(half * sizeof(double));
    if (!mag) return;
    for (int k=0;k<half;k++) mag[k] = cabs(X[k]);

    int K = (topK < half) ? topK : half;
    int *idx = malloc(K * sizeof(int));
    if (!idx) { free(mag); return; }
    for (int i=0;i<K;i++) idx[i] = -1;

    /* find top-K indices */
    for (int k=0;k<half;k++) {
        double val = mag[k];
        for (int p=0;p<K;p++) {
            if (idx[p] == -1 || val > mag[idx[p]]) {
                for (int q=K-1; q>p; q--) idx[q] = idx[q-1];
                idx[p] = k;
                break;
            }
        }
    }

    /* compute median (noise) */
    double *mag_copy = malloc(half * sizeof(double));
    if (!mag_copy) { free(mag); free(idx); return; }
    memcpy(mag_copy, mag, half * sizeof(double));
    qsort(mag_copy, half, sizeof(double), cmp_double);
    double noise = (half%2==1) ? mag_copy[half/2] : 0.5*(mag_copy[half/2-1]+mag_copy[half/2]);

    /* prepare for bars: use max among top-K for scaling */
    double max_top = 0.0;
    for (int p=0;p<K;p++) if (idx[p] >= 0 && mag[idx[p]] > max_top) max_top = mag[idx[p]];
    if (max_top < 1e-12) max_top = 1e-12;

    /* --- USER-FACING PRINT --- */
    printf("Output: fourier_output.csv and peak_report.txt\n");
    printf("Noise estimate (median magnitude): %.6e\n\n", noise);
    printf("— FFT Summary —\n");
    printf("Top Peaks:\n");

    const int MAX_BAR = 24;
    for (int p=0;p<K;p++) {
        int k = idx[p];
        if (k < 0) continue;
        double freq = (double)k * fs / (double)N;
        /* scale bar relative to max_top; ensure at least 1 block for visibility */
        int bar_len = (int)round((mag[k] / max_top) * MAX_BAR);
        if (bar_len < 1) bar_len = 1;
        if (bar_len > MAX_BAR) bar_len = MAX_BAR;
 printf(" %7.2f Hz | ", freq);

/* print UTF-8 “█” safely */
for (int i = 0; i < bar_len; i++) {
    fwrite("█", 3, 1, stdout); // UTF-8 block = 3 bytes
}

printf("\n");

    }

    /* dominant */
    if (idx[0] >= 0) {
        double dom_freq = (double)idx[0] * fs / (double)N;
        printf("\nDominant Frequency: %.2f Hz\n\n", dom_freq);
    } else {
        printf("\nDominant Frequency: N/A\n\n");
    }

    /* cute FFT cat */
    cat_fft_icon();

    free(mag); free(idx); free(mag_copy);
}

/* ---------- High level compute FFT, save CSV, analysis ---------- */
int compute_fft_and_save(const char *infile, double fs, const char *window_name, int zero_pad_to, const char *out_csv) {
    double *xr = NULL, *xi = NULL;
    int N = load_signal_from_txt(infile, &xr, &xi);
    if (N <= 0) {
        fprintf(stderr, "Error: cannot read input file or file empty.\n");
        free(xr); free(xi);
        return -1;
    }

    /* prepare real array and apply window */
    double *xr_win = malloc(N * sizeof(double));
    if (!xr_win) { free(xr); free(xi); return -1; }
    for (int i=0;i<N;i++) xr_win[i] = xr[i];
    apply_window(xr_win, N, window_name);

    /* choose M (fft length) */
    int M = N;
    if (zero_pad_to > 0) {
        M = zero_pad_to;
    } else {
        M = next_pow2(N);
    }
    if (M < 1) M = N;

    /* build complex buffer and zero-pad if needed */
    double complex *buf = calloc(M, sizeof(double complex));
    if (!buf) { free(xr); free(xi); free(xr_win); return -1; }
    for (int i=0;i<N;i++) buf[i] = xr_win[i] + I * xi[i];
    for (int i=N;i<M;i++) buf[i] = 0.0 + 0.0*I;

    /* do FFT */
    fft_iterative(buf, M, 0);

    /* write CSV up to Nyquist (0..fs/2) */
    FILE *fout = fopen(out_csv, "w");
    if (!fout) { fprintf(stderr,"Cannot open output file %s\n", out_csv); free(xr); free(xi); free(xr_win); free(buf); return -1; }
    fprintf(fout, "freq,real,imag,magnitude,phase\n");
    int half = M/2;
    for (int k=0;k<=half;k++) {
        double freq = (double)k * fs / (double)M;
        double complex Xk = buf[k];
        double re = creal(Xk), im = cimag(Xk);
        double mag = cabs(Xk);
        double ph = atan2(im, re);
        fprintf(fout, "%.9f,%.12e,%.12e,%.12e,%.12e\n", freq, re, im, mag, ph);
    }
    fclose(fout);

    /* create & save peak_report (quiet) */
    save_peak_report("peak_report.txt", buf, M, fs, 5);

        /* print concise user summary (noise + top5 bars + dominant + cat) */
    print_topk_summary(buf, M, fs, 5);

    /* ---- Ask user if they want ASCII waveform ---- */
    extern void ascii_prompt_and_plot(const double *data, int N, int width, int height);
    ascii_prompt_and_plot(xr_win, N, 80, 20);


    free(xr); free(xi); free(xr_win); free(buf);
    return 0;
}
