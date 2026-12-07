// Transform/transform_ui.c
// Self-contained transform menu: runs Laplace (writes CSV) and FFT (calls compute_fft_and_save).
// Uses headers in Transform/ for laplace/fourier, and ../ascii_ui.h, ../cat.h for ascii & cat.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <complex.h>

#include "laplace_transform.h"
#include "fourier_transform.h"

#include "../ascii_ui.h"
#include "../cat.h"

static void clear_screen(void) {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void run_transform_menu(void) {
    char buf[128];

    while (1) {
        clear_screen();
        cat_transform_icon(); /* show transform icon (static cat) */

        printf("=== Transform Calculator ===\n");
        printf("1 - Laplace Transform\n");
        printf("2 - Fourier Analysis (FFT)\n");
        printf("b - Back to main\n");
        printf("Your choice: ");

        if (!fgets(buf, sizeof(buf), stdin)) continue;
        if (buf[0] == 'b' || buf[0] == 'B') return;

        /* ---------- LAPLACE ---------- */
        if (buf[0] == '1') {
            int choice = 0;
            function_type func = FUNC_T;
            const char *func_name = "t";

            while (1) {
                printf("\nSelect function:\n");
                printf("1 - t^2\n2 - t\n3 - exp(t)\n4 - sin(t)\n5 - cos(t)\nEnter number (q to return): ");
                if (!fgets(buf, sizeof(buf), stdin)) break;
                if (buf[0] == 'q' || buf[0] == 'Q') break;
                choice = atoi(buf);
                switch (choice) {
                    case 1: func = FUNC_T2; func_name = "t^2"; break;
                    case 2: func = FUNC_T;  func_name = "t";  break;
                    case 3: func = FUNC_EXP; func_name = "exp(t)"; break;
                    case 4: func = FUNC_SIN; func_name = "sin(t)"; break;
                    case 5: func = FUNC_COS; func_name = "cos(t)"; break;
                    default:
                        printf("Invalid input. Try again.\n");
                        continue;
                }
                break;
            }
            if (choice == 0) { printf("Cancelled laplace.\nPress ENTER to continue..."); getchar(); continue; }

            printf("Selected function: %s\n", func_name);

            double sr_min, sr_max, sr_step, si_min, si_max, si_step;
            if (func == FUNC_EXP) {
                sr_min = 0.8; sr_max = 1.2; sr_step = 0.005;
                si_min = -0.5; si_max = 0.5; si_step = 0.005;
            } else if (func == FUNC_T2) {
                sr_min = 0.0; sr_max = 0.5; sr_step = 0.002;
                si_min = -0.5; si_max = 0.5; si_step = 0.002;
            } else if (func == FUNC_T) {
                sr_min = 0.0; sr_max = 1.0; sr_step = 0.005;
                si_min = -1.0; si_max = 1.0; si_step = 0.005;
            } else {
                sr_min = -2.0; sr_max = 2.0; sr_step = 0.05;
                si_min = -5.0; si_max = 5.0; si_step = 0.1;
            }

            FILE* fp1 = fopen("laplace_plane.csv", "w");
            if (!fp1) { perror("Cannot open laplace_plane.csv"); printf("Press ENTER..."); getchar(); continue; }
            fprintf(fp1, "s_real,s_imag,L_real,L_imag\n");
            for (double sr = sr_min; sr <= sr_max + 1e-12; sr += sr_step) {
                for (double si = si_min; si <= si_max + 1e-12; si += si_step) {
                    double complex s = sr + si * I;
                    if (func == FUNC_EXP && fabs(sr - 1.0) < 1e-12 && fabs(si) < 1e-12) continue;
                    double complex L = laplace_analytic(s, func);
                    fprintf(fp1, "%g,%g,%g,%g\n", creal(s), cimag(s), creal(L), cimag(L));
                }
            }
            fclose(fp1);
            printf("Created laplace_plane.csv\n");

            FILE* fp2 = fopen("laplace_curve.csv", "w");
            if (!fp2) { perror("Cannot open laplace_curve.csv"); printf("Press ENTER..."); getchar(); continue; }
            fprintf(fp2, "omega,ReL,ImL\n");
            double sigma = (func == FUNC_T || func == FUNC_T2) ? 0.01 : 0.0;
            for (double omega = 0.0; omega <= 20.0 + 1e-12; omega += 0.05) {
                if (sigma == 0.0 && fabs(omega) < 1e-12) {
                    fprintf(fp2, "%f,%f,%f\n", omega, NAN, NAN); continue;
                }
                double complex s = sigma + omega * I;
                double complex L = laplace_analytic(s, func);
                fprintf(fp2, "%f,%g,%g\n", omega, creal(L), cimag(L));
            }
            fclose(fp2);
            printf("Created laplace_curve.csv (sigma = %.3f)\n", sigma);

            printf("Press ENTER to continue...");
            getchar();
        }

        /* ---------- FOURIER (FFT) ---------- */
        else if (buf[0] == '2') {
            char fname[256];
            char window_choice[64];
            char tmp[64];
            double fs = 1000.0;
            int pad = 0;

            printf("Enter input filename (txt or csv) with 1 or 2 columns (real [imag]): ");
            if (!fgets(fname, sizeof(fname), stdin)) continue;
            fname[strcspn(fname, "\r\n")] = '\0';
            if (fname[0] == '\0') continue;

            printf("Enter sampling rate (Hz), e.g. 1000: ");
            if (!fgets(tmp, sizeof(tmp), stdin)) continue;
            fs = atof(tmp); if (fs <= 0.0) fs = 1000.0;

            printf("Window (none / hann / hamming): ");
            if (!fgets(window_choice, sizeof(window_choice), stdin)) continue;
            window_choice[strcspn(window_choice, "\r\n")] = '\0';
            if (window_choice[0] == '\0') strcpy(window_choice, "none");

            printf("Zero-pad to (power of two, 0 = auto next pow2): ");
            if (!fgets(tmp, sizeof(tmp), stdin)) continue;
            pad = atoi(tmp);

            /* compute FFT and let it print the concise summary */
            int rc = compute_fft_and_save(fname, fs, window_choice, pad, "fourier_output.csv");
            if (rc != 0) {
                printf("\nFFT failed.\n");
            }
            printf("Press ENTER to continue...");
            getchar();
        }

        else {
            printf("Invalid selection. Press ENTER to continue...");
            getchar();
        }
    }
}
