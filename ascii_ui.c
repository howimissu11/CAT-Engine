#define _POSIX_C_SOURCE 200809L
#include "ascii_ui.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <unistd.h>

/* ---------- helpers ---------- */
static void clear_screen(void) {
    /* ANSI clear + move cursor home */
    printf("\x1b[2J\x1b[H");
    fflush(stdout);
}

static void msleep(int ms) {
#if defined(_WIN32)
    Sleep(ms);
#else
    struct timespec ts;
    ts.tv_sec = ms / 1000;
    ts.tv_nsec = (ms % 1000) * 1000000;
    nanosleep(&ts, NULL);
#endif
}

/* ---------- waveform plot (time domain) ---------- */
void ascii_plot_waveform(const double *x, int N, int width, int height) {
    if (!x || N <= 0) return;
    if (width <= 8) width = 60;
    if (height <= 4) height = 12;

    /* compress samples into width columns (take max/min per column) */
    int step = (N + width - 1) / width;
  
    double global_max = -INFINITY, global_min = INFINITY;
    for (int i = 0; i < N; ++i) {
        if (x[i] > global_max) global_max = x[i];
        if (x[i] < global_min) global_min = x[i];
    }
    double span = global_max - global_min;
    if (span < 1e-12) span = 1.0; /* avoid div0 */

    /* build columns */
    double *col_hi = malloc(sizeof(double) * width);
    double *col_lo = malloc(sizeof(double) * width);
    if (!col_hi || !col_lo) { free(col_hi); free(col_lo); return; }

    for (int c = 0; c < width; ++c) {
        int start = c * step;
        int end = start + step;
        if (end > N) end = N;
        col_hi[c] = -INFINITY; col_lo[c] = INFINITY;
        if (start >= end) { col_hi[c] = col_lo[c] = 0.0; continue; }
        for (int i = start; i < end; ++i) {
            if (x[i] > col_hi[c]) col_hi[c] = x[i];
            if (x[i] < col_lo[c]) col_lo[c] = x[i];
        }
    }

    /* allocate canvas rows x cols (height x width) */
    char *canvas = malloc((size_t)height * width);
    if (!canvas) { free(col_hi); free(col_lo); return; }
    for (int r=0;r<height;r++) for (int c=0;c<width;c++) canvas[r*width + c] = ' ';

    /* map value to row index (0..height-1) (0 top) */
    for (int c = 0; c < width; ++c) {
        double hi = (col_hi[c] - global_min) / span;
        double lo = (col_lo[c] - global_min) / span;
        int rhi = height - 1 - (int)round(hi * (height - 1));
        int rlo = height - 1 - (int)round(lo * (height - 1));
        if (rhi < 0) rhi = 0; if (rhi >= height) rhi = height-1;
        if (rlo < 0) rlo = 0; if (rlo >= height) rlo = height-1;
        if (rlo > rhi) { int t=rhi; rhi=rlo; rlo=t; } /* swap if necessary */

        /* draw vertical segment for this column */
        for (int r = rlo; r <= rhi; ++r) canvas[r*width + c] = '|';
        /* mark center sample line */
        int rc = height/2;
        canvas[rc*width + c] = (canvas[rc*width + c] == '|') ? '+' : '-';
    }

    /* print top-to-bottom */
    printf("\n--- Waveform (time domain) ---\n");
    for (int r = 0; r < height; ++r) {
        /* left margin with amplitude label for first/last rows */
        if (r == 0) printf("%8.4g ┤ ", global_max);
        else if (r == height-1) printf("%8.4g ┤ ", global_min);
        else printf("         │ ");
        for (int c = 0; c < width; ++c) putchar(canvas[r*width + c]);
        putchar('\n');
    }
    printf("         └─");
    for (int i = 0; i < width; ++i) putchar('-');
    printf("\n");

    free(canvas); free(col_hi); free(col_lo);
}

/* ---------- spectrum bar plot (frequency domain) ---------- */
void ascii_plot_spectrum(const double *mag, const double *freq, int M, int width) {
    if (!mag || M <= 0) return;
    if (width < 20) width = 60;

    /* compress M into width columns */
    int step = (M + width - 1) / width;
    double *col_val = malloc(width * sizeof(double));
    if (!col_val) return;
    double vmax = 0.0;
    for (int c=0;c<width;c++) {
        int start = c * step;
        int end = start + step;
        if (end> M) end = M;
        double mv = 0.0;
        for (int k=start;k<end;k++) if (mag[k] > mv) mv = mag[k];
        col_val[c] = mv;
        if (mv > vmax) vmax = mv;
    }
    if (vmax <= 0) vmax = 1e-12;

    /* draw bars vertically, fixed height 16 */
    int height = 16;
    printf("\n--- Spectrum (0 .. Nyquist) ---\n");
    for (int row = height-1; row >= 0; --row) {
        double thresh = ((double)row + 0.5) / (double)height * vmax;
        for (int c=0;c<width;c++) {
            if (col_val[c] >= thresh) putchar('#');
            else putchar(' ');
        }
        putchar('\n');
    }

    /* x-axis labels: show three labels (start, mid, end) */
    double fmid = (freq && M>1 ? freq[M/2] : (M/2));
    double fend = (freq && M>0 ? freq[M-1] : (M-1));
    printf("0Hz");
    int pad = width - 12;
    if (pad < 0) pad = 0;
    for (int i=0;i<pad/2;i++) putchar(' ');
    printf("%.3g Hz", fmid);
    for (int i=0;i<pad - pad/2;i++) putchar(' ');
    printf("%.3g Hz\n", fend);

    free(col_val);
}

/* ---------- coarse preview (coarse bins) ---------- */
void ascii_coarse_preview(const double *mag, int M, int columns) {
    if (!mag || M<=0) return;
    if (columns < 10) columns = 10;
    int step = (M + columns - 1) / columns;
    double vmax = 0.0;
    for (int k=0;k<M;k++) if (mag[k] > vmax) vmax = mag[k];
    if (vmax <= 0) vmax = 1e-12;
    printf("\nASCII Spectrum preview (coarse):\n");
    for (int b=0;b<columns;b++) {
        int idx = b * step;
        if (idx >= M) idx = M-1;
        double v = mag[idx];
        int bar = (int)round((v / vmax) * 40.0);
        printf("%7.2f Hz | ", (double)idx);
        for (int i=0;i<bar;i++) putchar('#');
        printf(" (%.3e)\n", v);
    }
}

/* ---------- Banner and cat animation ---------- */
void print_banner(const char *title) {
    if (!title) title = "FINAL PROJECT - CLI TOOL";
    clear_screen();
    printf(
"   /\\_/\\       _______________________________\n"
"  ( o.o )     |  %s  |\n"
"   > ^ <       -------------------------------\n\n",
    title);
}

/* two-frame cat blink */
static void print_cat_frame(int eyes_open) {
    if (eyes_open) {
        printf("   /\\_/\\\n");
        printf("  ( o.o )\n");
        printf("   > ^ <\n");
    } else {
        printf("   /\\_/\\\n");
        printf("  ( -.- )\n");
        printf("   > ^ <\n");
    }
}

void animate_cat_blink(int nframes, int delay_ms) {
    for (int i = 0; i < nframes; ++i) {
        clear_screen();
        print_cat_frame(1);
        msleep(delay_ms);
        clear_screen();
        print_cat_frame(0);
        msleep(delay_ms);
    }
    /* final open */
    clear_screen();
    print_cat_frame(1);
}

/* ---------- New helper: prompt user then plot waveform ----------
   This is intended to be called by the caller (e.g. after FFT finishes),
   passing the time-domain samples (or any array you want to visualize).
   If user answers 'y' (case-insensitive), the waveform is drawn.
*/
void ascii_prompt_and_plot(const double *data, int N, int width, int height) {
    if (!data || N <= 0) {
        printf("(No waveform data to plot.)\n");
        return;
    }
    char buf[8];
    printf("Print ASCII waveform? (y/n): ");
    if (!fgets(buf, sizeof(buf), stdin)) return;
    if (buf[0] == 'y' || buf[0] == 'Y') {
        clear_screen();
        ascii_plot_waveform(data, N, width, height);
        printf("\nPress ENTER to continue...");
        getchar();
    } else {
        /* consume leftover newline if any (already consumed by fgets) */
    }
}
/* -----------------------------------------------------------
   Oscilloscope-style waveform display with ENGINEER CAT
   Draws a fixed box + waveform inside + cat above.
   ----------------------------------------------------------- */
void ascii_plot_scope_with_cat(const double *x, int N)
{
    if (!x || N <= 0) {
        printf("(No data for oscilloscope)\n");
        return;
    }

    /* ---- Display cat ---- */
    printf("          /\\_/\\   Oscilloscope Mode\n");
    printf("         ( •̀ᴗ•́ ) ノ\n");
    printf("          > ^ <\n\n");

    /* ---- Box dimensions ---- */
    const int WIDTH  = 48;   /* inside width */
    const int HEIGHT = 10;   /* inside height */

    /* ---- Find min/max for scaling ---- */
    double xmax = -1e300, xmin = 1e300;
    for (int i = 0; i < N; ++i) {
        if (x[i] > xmax) xmax = x[i];
        if (x[i] < xmin) xmin = x[i];
    }
    double span = xmax - xmin;
    if (span < 1e-12) span = 1.0;

    /* ---- Print top frame ---- */
    printf(" ┌");
    for (int i = 0; i < WIDTH; ++i) printf("─");

    printf("┐\n");

    /* ---- Main drawing area ---- */
    for (int r = 0; r < HEIGHT; ++r) {
        printf(" │");

        for (int c = 0; c < WIDTH; ++c) {
            /* map column to index in x[] */
            int idx = (long)c * N / WIDTH;
            if (idx >= N) idx = N - 1;

            /* map signal value to row */
            double norm = (x[idx] - xmin) / span;
            int signal_r = HEIGHT - 1 - (int)round(norm * (HEIGHT - 1));
            if (signal_r == r)
                putchar('*');
            else
                putchar(' ');
        }

        printf("│\n");
    }

    /* ---- Bottom frame ---- */
    printf(" └");
    for (int i = 0; i < WIDTH; ++i) printf("─");

    printf("┘\n\n");
}
