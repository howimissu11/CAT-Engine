/* Matrix/matrix_ui.c
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>     /* for sleep() */
#include "matrix.h"
#include "matrix_ui.h"
#include "cat.h"

static int get_user_input(int min, int max);


static void main_menu_local(void);
static void matrix_management_menu(void);
static void matrix_operations_menu(void);
static void file_operations_menu(void);

static void list_matrices_print(void);
static void pause_and_continue(void);
static void clear_screen(void);

/* Entry: show cat icon for 1 second, then enter the menu.
   This avoids the cat "flashing" and matches Transform's UX.
*/
void run_matrix_menu(void) {
    clear_screen();

    /* -------- Matrix Intro Cat (Simple & Clean, same style as Laplace) -------- */
    printf(" /\\_/\\   MATRIX MENU\n");
    printf("( •ᴗ• )   Add / Determinant\n");
    printf(" > ^ <   Multiply-Transpose\n\n");

    
    fflush(stdout);
    sleep(1);

    /* Then go to your existing menu */
    main_menu_local();
}




/* helpers */
static int is_integer_str(const char *s) {
    if (!s || !*s) return 0;
    if (*s=='+'||*s=='-') s++;
    if (!*s) return 0;
    while (*s) {
        if (!isdigit((unsigned char)*s)) return 0;
        s++;
    }
    return 1;
}

static int get_user_input(int min, int max) {
    char buf[128];
    int value = 0;
    while (1) {
        printf("Select: ");
        if (!fgets(buf, sizeof(buf), stdin)) exit(1);
        buf[strcspn(buf, "\r\n")] = '\0';
        if (!is_integer_str(buf)) {
            printf("Enter an integer!\n");
            continue;
        }
        value = (int)strtol(buf, NULL, 10);
        if (value < min || value > max) {
            printf("Please enter a number between %d and %d!\n", min, max);
            continue;
        }
        return value;
    }
}



static void pause_and_continue(void) {
    printf("\nPress Enter to continue...");
    getchar();
}

static void clear_screen(void) {
#ifdef _WIN32
    system("cls");
#else
    system("clear"); // Mac/Linux
#endif
}

/* menus */
static void main_menu_local(void) {
    while (1) {
        clear_screen();
        /* keep UI simple and stable — no cat re-draw here (we showed it at entry) */
        printf("\n1. Matrix Management\n2. Matrix Operations\n3. File Operations\n4. Back\n");
        int choice = get_user_input(1,4);
        switch(choice) {
            case 1: matrix_management_menu(); break;
            case 2: matrix_operations_menu(); break;
            case 3: file_operations_menu(); break;
            case 4: return; /* return to top-level main */
        }
    }
}

static void matrix_management_menu(void) {
    while (1) {
        clear_screen();
        printf("\n-- Matrix Management --\n");
        printf("1. Create Matrix\n2. List Matrices\n3. Print Matrix\n4. Delete Matrix\n5. Back\n");
        int c = get_user_input(1,5);
        if (c==5) break;
        if (c==1) {
            Matrix m;
            createMatrix(&m);
            int idx = add_matrix_to_store(&m);
            if (idx >= 0) {
                printf("Stored at index %d\n", idx);
                printf("Loaded matrix at index %d:\n", idx);
                printMatrix(&matrices[idx]);
            } else {
                printf("Storage full!\n");
            }
            pause_and_continue();
        } else if (c==2) {
            list_matrices_print();
            pause_and_continue();
        } else if (c==3) {
            if (matrix_count==0) { printf("No matrices.\n"); pause_and_continue(); continue; }
            printf("Index: ");
            int idx = get_user_input(0, matrix_count-1);
            printf("Matrix at index %d:\n", idx);
            printMatrix(&matrices[idx]);
            pause_and_continue();
        } else if (c==4) {
            if (matrix_count==0) { printf("No matrices to delete.\n"); pause_and_continue(); continue; }
            printf("Index: ");
            int idx = get_user_input(0, matrix_count-1);
            for (int i=idx;i<matrix_count-1;i++) matrices[i]=matrices[i+1];
            matrix_count--;
            printf("Deleted index %d. New count: %d\n", idx, matrix_count);
            pause_and_continue();
        }
    }
}

static void matrix_operations_menu(void) {
    while (1) {
        clear_screen();
        printf("\n-- Matrix Operations --\n");
        printf("-- Basic Operations --\n");
        printf("1. Add\n2. Subtract\n3. Multiply\n4. Transpose\n5. Determinant\n6. Inverse\n");
        printf("-- Advanced Operations --\n");
        printf("7. Identify Properties\n8. Multiply-Transpose (A^T*A or A^T*B)\n9. Back\n");
        int c = get_user_input(1,9);
        if (c==9) break;

        if (c>=1 && c<=3) {
            if (matrix_count < 2) { printf("Need at least 2 matrices stored.\n"); pause_and_continue(); continue; }
            printf("Left index: ");
            int i = get_user_input(0, matrix_count-1);
            printf("Right index: ");
            int j = get_user_input(0, matrix_count-1);
            Matrix result;
            int rc = -1;
            if (c==1) rc = addMatrices(&matrices[i], &matrices[j], &result);
            if (c==2) rc = subtractMatrices(&matrices[i], &matrices[j], &result);
            if (c==3) rc = multiplyMatrices(&matrices[i], &matrices[j], &result);
            if (rc==0) {
                int idx = add_matrix_to_store(&result);
                if (idx>=0) { printf("Result stored at index %d\n", idx); printMatrix(&matrices[idx]); }
                else printf("Storage full, cannot store result.\n");
            } else printf("Operation failed (dimension mismatch?)\n");
            pause_and_continue();
        } else if (c==4) {
            if (matrix_count==0) { printf("No matrices.\n"); pause_and_continue(); continue; }
            printf("Index: ");
            int i = get_user_input(0, matrix_count-1);
            Matrix out;
            if (transposeMatrix(&matrices[i], &out)==0) {
                int idx = add_matrix_to_store(&out);
                printf("Transpose stored at index %d\n", idx);
                printMatrix(&matrices[idx]);
            } else printf("Transpose failed.\n");
            pause_and_continue();
        } else if (c==5) {
            if (matrix_count==0) { printf("No matrices.\n"); pause_and_continue(); continue; }
            printf("Index: ");
            int i = get_user_input(0, matrix_count-1);
            double det;
            if (determinant(&matrices[i], &det)==0) {
                printf("determinant = %.8g\n", det);
            } else printf("Determinant failed (non-square?)\n");
            pause_and_continue();
        } else if (c==6) {
            if (matrix_count==0) { printf("No matrices.\n"); pause_and_continue(); continue; }
            printf("Index: ");
            int i = get_user_input(0, matrix_count-1);
            Matrix out;
            if (inverseMatrix(&matrices[i], &out)==0) {
                int idx = add_matrix_to_store(&out);
                printf("Inverse stored at index %d\n", idx);
                printMatrix(&matrices[idx]);
            } else {
                printf("Matrix is singular or near-singular.\n");
            }
            pause_and_continue();
        } else if (c==7) {
            if (matrix_count==0) { printf("No matrices.\n"); pause_and_continue(); continue; }
            printf("Index: ");
            int i = get_user_input(0, matrix_count-1);
            char buf[512];
            identify_properties_text(&matrices[i], buf, sizeof(buf));
            printf("%s", buf);
            pause_and_continue();
        } else if (c==8) {
            if (matrix_count==0) { printf("No matrices.\n"); pause_and_continue(); continue; }
            printf("Multiply-Transpose mode:\n1) A^T * A\n2) A^T * B\n");
            int mode = get_user_input(1,2);
            if (mode==1) {
                printf("A index: ");
                int a = get_user_input(0, matrix_count-1);
                Matrix out;
                if (multiplyTranspose_AAt(&matrices[a], &out)==0) {
                    int idx = add_matrix_to_store(&out);
                    printf("Result A^T*A stored at index %d\n", idx);
                    printMatrix(&matrices[idx]);
                } else printf("Failed A^T*A\n");
                pause_and_continue();
            } else {
                if (matrix_count < 2) { printf("Need at least 2 matrices.\n"); pause_and_continue(); continue; }
                printf("A index: "); int a = get_user_input(0, matrix_count-1);
                printf("B index: "); int b = get_user_input(0, matrix_count-1);
                Matrix out;
                if (multiplyTranspose_AtB(&matrices[a], &matrices[b], &out)==0) {
                    int idx = add_matrix_to_store(&out);
                    printf("Result A^T*B stored at index %d\n", idx);
                    printMatrix(&matrices[idx]);
                } else printf("Failed A^T*B\n");
                pause_and_continue();
            }
        }
    }
}

static void file_operations_menu(void) {
    while (1) {
        clear_screen();
        printf("\n-- File Operations --\n1. Save Matrix\n2. Load Matrix\n3. Back\n");
        int c = get_user_input(1,3);
        if (c==3) break;
        char fname[256];
        if (c==1) {
            if (matrix_count==0) { printf("No matrices to save.\n"); pause_and_continue(); continue; }
            printf("Index: "); int idx = get_user_input(0, matrix_count-1);
            printf("Filename: ");
            if (!fgets(fname, sizeof(fname), stdin)) continue;
            fname[strcspn(fname, "\r\n")] = '\0';
            if (save_matrix_to_file(fname, idx)==0) printf("Saved.\n"); else printf("Save failed.\n");
            pause_and_continue();
        } else if (c==2) {
            printf("Filename: ");
            if (!fgets(fname, sizeof(fname), stdin)) continue;
            fname[strcspn(fname, "\r\n")] = '\0';
            int idx = load_matrix_from_file(fname);
            if (idx >= 0) {
                printf("Loaded.\n");
                printf("Loaded matrix at index %d:\n", idx);
                printMatrix(&matrices[idx]);
            } else {
                printf("Fail.\n");
            }
            pause_and_continue();
        }
    }
}

static void list_matrices_print(void) {
    if (matrix_count==0) { printf("No matrices stored.\n"); return; }
    for (int i=0;i<matrix_count;i++) {
        printf("[%d] %dx%d\n", i, matrices[i].rows, matrices[i].cols);
    }
}
