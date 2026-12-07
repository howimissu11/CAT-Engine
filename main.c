/* main.c -- top-level launcher */
#include <stdio.h>
#include <stdlib.h>
#include "Transform/transform_ui.h"
#include "Matrix/matrix_ui.h"
#include "ascii_ui.h"
#include "cat.h"


static void clear_screen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

int main(void) {
    cat_blink_title();       // ① when enter , wink cat
    clear_screen();
    cat_main_menu_icon();    // ② main manu cat
    char choice;
    while (1) {
     
        printf("=============================================\n");
        printf("        CAT PROJECT – MAIN INTERFACE\n");
        printf("=============================================\n");
        printf("1 - Transform Calculator\n");
        printf("2 - Matrix Calculator\n");
        printf("q - Quit\n");
        printf("---------------------------------------------\n");
        printf("Your choice: ");
        choice = getchar();
        while (getchar() != '\n'); // flush stdin

        if (choice == '1') {
    run_transform_menu();
} else if (choice == '2') {
    run_matrix_menu();

} else if (choice == 'q' || choice == 'Q') {
    printf("Exiting...\n");
    return 0;
} else {
    printf("Invalid selection. Press ENTER to continue...\n");
    getchar();
}

    }
    return 0;
}
