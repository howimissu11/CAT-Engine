#ifndef FOURIER_TRANSFORM_H
#define FOURIER_TRANSFORM_H

#include <complex.h>

/* I/O and helper */
int load_signal_from_txt(const char *filename, double **xr, double **xi);
int next_pow2(int n);
void apply_window(double *x, int N, const char *window_name);
double *zero_pad(const double *x, int N, int M);

/* FFT */
void fft_iterative(double complex *buf, int N, int inverse);

/* High-level */
int compute_fft_and_save(const char *infile,
                         double sampling_rate,
                         const char *window_name,
                         int zero_pad_to,
                         const char *out_csv);

/* Analysis & report */
void analyze_spectrum(double complex *X, int N, double fs, int topK);
void save_peak_report(const char *filename, double complex *X, int N, double fs, int topK);

/* ASCII preview */
void ascii_spectrum_preview(double complex *X, int N, double fs, int columns);
void ascii_print_spectrum(double *mag, int N);

#endif
