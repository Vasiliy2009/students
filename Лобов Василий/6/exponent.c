#include "exponent.h"
#include <math.h>


double exponent(double x, int n, double eps, int *terms) {
    double sum = 0.0;
    double term = 1.0;
    int count = 0;

    if (x == 0.0) {
        *terms = 1;
        return 1.0;
    }

    double lagrange_k = 1.0;
    if (x > 0.0) {
        lagrange_k = exp(x);
    }

    for(int i = 0; i < n; i++) {
        if (n > fabs(x) && fabs(term) * lagrange_k < eps) {
            break;
        }
        sum += term;
        count++;
        term = term * x / (i + 1);
    }
    *terms = count;
    return sum;
}