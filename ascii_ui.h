#ifndef ASCII_UI_H
#define ASCII_UI_H

#include <stddef.h>

/* Time-domain waveform */
void ascii_plot_waveform(const double *x, int N, int width, int height);

/* Spectrum bar plot */
void ascii_plot_spectrum(const double *mag, const double *freq, int M, int width);

/* Small coarse spectrum preview */
void ascii_coarse_preview(const double *mag, int M, int columns);

/* Banner and cat animations */
void print_banner(const char *title);
void animate_cat_blink(int nframes, int delay_ms);

/* Simple waveform test */
void ascii_waveform_test();

/* NEW: Prompt and plot */
void ascii_prompt_and_plot(const double *x, int N, int width, int height);

void ascii_plot_scope_with_cat(const double *x, int N);

#endif
