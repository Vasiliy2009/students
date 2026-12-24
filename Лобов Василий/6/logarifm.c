#include "logarifm.h"
#include <stdio.h>
#include <math.h>


double logarifm(double x, int n, double eps, int *terms) {
    if (x <= 0.0 || x > 2.0) {
        printf("Error cann't evaluate log for %lf \n", x);
        *terms = 0;
        return NAN;
    }
    double sum = 0.0;
    double t = x - 1.0;
    double term = t;
    int count = 0;
    double denom_lagrange = (x < 0.0) ? (1.0 + x) : 1.0;

    for (int i = 1; i <= n; i++) {
        double error_bound = (x < 0.0) ? (fabs(term) / denom_lagrange) : fabs(term);
        if (error_bound < eps) {
            break;
        }
        sum += term;
        count++;
        term = -term * t * i / (i + 1);
        if (x < 0.0) {
            denom_lagrange *= (1.0 + x);
        }
    }
    *terms = count;
    return sum;
}
