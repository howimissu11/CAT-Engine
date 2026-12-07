#include <stdio.h>
#include <unistd.h>
#include "cat.h"

static void clear(void) {
    printf("\033[2J\033[H");
    fflush(stdout);
}

/* --------------------------
   1) Splash screen: blinking cat + large title
--------------------------- */
void cat_blink_title(void) {
    clear();

    const char* open_eye =
        "  /\\_/\\  \n"
        " ( o.o )   WELCOME TO\n"
        "  > ^ <    CAT CALCULATOR\n";

    const char* closed_eye =
        "  /\\_/\\  \n"
        " ( -.- )   WELCOME TO\n"
        "  > ^ <    CAT CALCULATOR\n";

    for (int i = 0; i < 3; i++) {
        clear();
        printf("%s", open_eye);
        fflush(stdout);
        usleep(300000);

        clear();
        printf("%s", closed_eye);
        fflush(stdout);
        usleep(200000);
    }

    clear();
    printf("%s", open_eye);
    fflush(stdout);
    usleep(400000);
}

/* --------------------------
   2) main menu
--------------------------- */
void cat_main_menu_icon(void) {
    printf(
        "  /\\_/\\   MAIN MENU\n"
        " ( o.o )  CAT (Computing & Transform) Engine\n"
        "  > ^ <\n\n"
    );
}

/* --------------------------
   3) Transform cat
--------------------------- */
void cat_transform_icon(void) {
    printf(
        "  /\\_/\\   TRANSFORM MENU\n"
        " ( •_• )  Laplace / Fourier\n"
        "  > ^ <\n\n"
    );
}

/* --------------------------
   4) Matrix cat
--------------------------- */
void cat_matrix_icon(void) {
    printf(
        "  /\\_/\\   MATRIX MENU\n"
        " ( •ᴗ• )  Matrix Operations\n"
        "  > ^ <\n\n"
    );
}

/* --------------------------
   5) FFT finished,bonus cat
--------------------------- */
void cat_fft_icon(void) {
    printf(
        "  /\\_/\\   FFT DONE!\n"
        " ( ^ᗜ^ )  Frequency Saved.\n"
        "  > ^ <\n\n"
    );
}
