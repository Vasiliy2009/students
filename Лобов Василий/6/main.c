#include <stdio.h>
#include <math.h>
#include "sinus.h"
#include "cosinus.h"
#include "exponent.h"
#include "logarifm.h"

struct func {
    const char *name;
    double (*lib_func)(double);
    double (*ref_func)(double, int, double, int *);
};

int mode1() {
    const struct func functions[] = {
        { "sin", sin, sinus },
        { "cos", cos, cosinus },
        { "exp", exp, exponent },
        { "log", log, logarifm }
    };
    size_t length = sizeof(functions) / sizeof((functions)[0]);
    int choice, n, terms = 0; 
    double x, eps, libres, tres;

    printf("choose function(");
    for(int i = 0; i < length; i++) {
        printf("%d - %s,\t", i + 1, functions[i].name);
    }
    printf("): ");
    scanf(" %d", &choice);
    if (choice < 1 || length + 1 <= choice) {
        printf("Error: no such function \n");
        return -1;
    }

    printf("Enter x: ");
    scanf(" %lf", &x);

    printf("Enter estimation: ");
    scanf(" %lf", &eps);
    if (eps < 0.000001 || eps > 1.0) {
        printf("Error: eps is out of range \n");
        return -1;
    }

    printf("Enter steps(1-1000): ");
    scanf(" %d", &n);
    if (n < 1 || 1000 < n) {
        printf("Error: n is out of range \n");
        return -1;
    }

    printf("output: \n");
    libres = functions[choice - 1].lib_func(x);
    printf("library: %f \n", libres);
    tres = functions[choice - 1].ref_func(x, n, eps, &terms);
    if (isnan(tres)) {
        printf("Error: calculation failed \n");
        return -1;
    }
    printf("tailor: %f \n", tres);
    printf("terms: %d \n", terms);
    printf("difference: %lf \n", fabs(tres - libres));

    return 0;
}

int mode2() {
    const struct func functions[] = {
        { "sin", sin, sinus },
        { "cos", cos, cosinus },
        { "exp", exp, exponent },
        { "log", log, logarifm }
    };
    size_t length = sizeof(functions) / sizeof((functions)[0]);
    int choice, n, terms = 0; 
    double x, eps = 0.00000000001, libres, tres;

    printf("choose function(");
    for(int i = 0; i < length; i++) {
        printf("%d - %s,\t", i + 1, functions[i].name);
    }
    printf("): ");
    scanf(" %d", &choice);
    if (choice < 1 || length + 1 <= choice) {
        printf("Error: no such function \n");
        return -1;
    }

    printf("Enter x: ");
    scanf(" %lf", &x);

    printf("Enter tries(1-1000): ");
    scanf(" %d", &n);
    if (n < 1 || 1000 < n) {
        printf("Error: n is out of range \n");
        return -1;
    }

    printf("output: \n");
    libres = functions[choice - 1].lib_func(x);
    printf("library: %f \n", libres);
    printf("  N  |   value   |   diff   \n");
    printf("---------------------------\n");
    for(int i = 1; i <= n; i++) {
        tres = functions[choice - 1].ref_func(x, i, eps, &terms);
        if (isnan(tres)) {
            printf("%4d |    error    | \n", i);
        } else {
            printf("%4d | %9.6f | %10.8f \n", i, tres, fabs(tres - libres));
        }
    }
    return 0;
}


int main() {
    int d = 1;
    printf("choose mode (1-default or 2):");
    scanf(" %d", &d);
    switch (d)
    {
    case 1:
        mode1();
        break;
    case 2:
        mode2();
        break;
    
    default:
        printf("Wrong mode \n");
        break;
    }

}