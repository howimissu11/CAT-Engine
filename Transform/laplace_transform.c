#include "laplace_transform.h"
#include <math.h>
#include <complex.h>

/* -----------------------------
   f(t) 数值函数
   ----------------------------- */
double f(double t, function_type func) {
    switch(func){
        case FUNC_T2: return t * t;
        case FUNC_T:  return t;
        case FUNC_EXP:return exp(t);
        case FUNC_SIN:return sin(t);
        case FUNC_COS:return cos(t);
        default: return 0.0;
    }
}

/* -----------------------------
   Simpson 数值积分
   ----------------------------- */
double complex laplace_numeric(double complex s, function_type func) {
    double a = 0.0;
    double b = 20.0;
    int N = 2000;
    double h = (b - a) / N;
    double complex sum = 0.0 + 0.0 * I;

    for(int i=0;i<=N;i++){
        double t = a + i*h;
        double w = cexp(-s * t);
        double coeff = (i==0 || i==N) ? 1.0 : ((i%2==0)?2.0:4.0);
        sum += coeff * f(t, func) * w;
    }

    return sum * (h/3.0);
}

/* -----------------------------
   解析式
   ----------------------------- */
double complex laplace_analytic(double complex s, function_type func) {
    switch(func){
        case FUNC_T2: return 2.0 / (s*s*s);      // Laplace{t^2} = 2/s^3
        case FUNC_T:  return 1.0 / (s*s);        // Laplace{t} = 1/s^2
        case FUNC_EXP:return 1.0 / (s - 1.0);    // Laplace{exp(t)} = 1/(s-1)
        case FUNC_SIN:return 1.0 / (s*s + 1.0);  // Laplace{sin(t)} = 1/(s^2+1)
        case FUNC_COS:return s / (s*s + 1.0);    // Laplace{cos(t)} = s/(s^2+1)
        default: return 0.0 + 0.0*I;
    }
}
