#ifndef LAPLACE_TRANSFORM_H
#define LAPLACE_TRANSFORM_H

#include <complex.h>

/* Enumerate function types */
typedef enum {
    FUNC_T2,
    FUNC_T,
    FUNC_EXP,
    FUNC_SIN,
    FUNC_COS
} function_type;

/* function f(t) */
double f(double t, function_type func);

/* Numerical integration (Simpson) to find L(s) */
double complex laplace_numeric(double complex s, function_type func);

/* Analytical formula L(s) */
double complex laplace_analytic(double complex s, function_type func);

#endif
