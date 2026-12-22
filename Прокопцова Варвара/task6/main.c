#include <stdio.h>
#include <math.h>
#include <windows.h>

// Указатели на функции: для ряда Тейлора и для эталонной функции из math.h
typedef double (*TaylorFunc)(double x, int n_max, double eps, int *count);
typedef double (*RefFunc)(double x);

// 1. sin(x) = x - x^3/3! + x^5/5! - ...
double taylor_sin(double x, int n_max, double eps, int *count) {
    double term = x;
    double sum = 0.0;
    int n = 0;

    while (n < n_max && fabs(term) >= eps) {
        sum += term;
        n++;
        term = -term * x * x / ((2 * n) * (2 * n + 1));
    }
    *count = n;
    return sum;
}

// 2. cos(x) = 1 - x^2/2! + x^4/4! - ...
double taylor_cos(double x, int n_max, double eps, int *count) {
    double term = 1.0;
    double sum = 0.0;
    int n = 0;

    while (n < n_max && fabs(term) >= eps) {
        sum += term;
        n++;
        term = -term * x * x / ((2 * n - 1) * (2 * n));
    }
    *count = n;
    return sum;
}

// 3. exp(x) = 1 + x/1! + x^2/2! + ...
double taylor_exp(double x, int n_max, double eps, int *count) {
    double term = 1.0;
    double sum = 0.0;
    int n = 0;

    while (n < n_max && fabs(term) >= eps) {
        sum += term;
        n++;
        term = term * x / n;
    }
    *count = n;
    return sum;
}

// 4. ch(x) = 1 + x^2/2! + x^4/4! + ... (гиперболический косинус)
double taylor_ch(double x, int n_max, double eps, int *count) {
    double term = 1.0;
    double sum = 0.0;
    int n = 0;

    while (n < n_max && fabs(term) >= eps) {
        sum += term;
        n++;
        term = term * x * x / ((2 * n - 1) * (2 * n));
    }
    *count = n;
    return sum;
}

// Выбор пары указателей на функции по номеру из меню
void select_function(int choice, TaylorFunc *t_func, RefFunc *r_func) {
    if (choice == 1) {
        *t_func = taylor_sin;
        *r_func = sin;
    } else if (choice == 2) {
        *t_func = taylor_cos;
        *r_func = cos;
    } else if (choice == 3) {
        *t_func = taylor_exp;
        *r_func = exp;
    } else if (choice == 4) {
        *t_func = taylor_ch;
        *r_func = cosh;
    }
}

// Режим 1: однократный расчет
void run_single_mode(TaylorFunc t_func, RefFunc r_func) {
    double x, eps;
    int n_max, count = 0;

    printf("Введите точку x: ");
    scanf("%lf", &x);
    printf("Введите точность eps (от 0.000001): ");
    scanf("%lf", &eps);
    printf("Введите макс. число слагаемых N (от 1 до 1000): ");
    scanf("%d", &n_max);

    if (eps < 0.000001 || n_max < 1 || n_max > 1000) {
        printf("Ошибка: некорректная точность или число слагаемых!\n");
        return;
    }

    double ref_val = r_func(x);
    double approx_val = t_func(x, n_max, eps, &count);
    double diff = fabs(ref_val - approx_val);

    printf("\n Результат расчета \n");
    printf("Эталонное значение:     %.10lf\n", ref_val);
    printf("Вычисленная оценка:     %.10lf\n", approx_val);
    printf("Разница (погрешность):  %.10lf\n", diff);
    printf("Вычислено слагаемых:    %d\n", count);
}

// Режим 2: серийный эксперимент
void run_series_mode(TaylorFunc t_func, RefFunc r_func) {
    double x;
    int n_max;

    printf("Введите точку x: ");
    scanf("%lf", &x);
    printf("Введите число экспериментов NMax (от 1 до 25): ");
    scanf("%d", &n_max);

    if (n_max < 1 || n_max > 25) {
        printf("Ошибка: NMax должно быть от 1 до 25!\n");
        return;
    }

    double ref_val = r_func(x);
    printf("\n Эталонное значение: %.10lf\n\n", ref_val);
    printf("%-12s | %-18s | %-18s\n", "Слагаемых", "Оценка функции", "Разница");
    printf("--------------------------------------------------------\n");

    for (int k = 1; k <= n_max; k++) {
        int count = 0;
        // Передаем eps = 0.0, чтобы ряд считался строго до k слагаемых
        double approx_val = t_func(x, k, 0.0, &count);
        double diff = fabs(ref_val - approx_val);
        printf("%-12d | %-18.10lf | %-18.10lf\n", k, approx_val, diff);
    }
    printf("--------------------------------------------------------\n");
}

int main() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    int mode, f_choice;
    TaylorFunc t_func = NULL;
    RefFunc r_func = NULL;

    printf(" РАСЧЕТ ФУНКЦИЙ ЧЕРЕЗ РЯД ТЕЙЛОРА \n");
    printf("Выберите режим работы:\n");
    printf("1. Однократный расчет функции в точке\n");
    printf("2. Серийный эксперимент\n");
    printf("Режим: ");
    scanf("%d", &mode);

    if (mode != 1 && mode != 2) {
        printf("Ошибка: неверный режим!\n");
        return 1;
    }

    printf("\n Выберите функцию:\n");
    printf("1. sin(x)\n");
    printf("2. cos(x)\n");
    printf("3. exp(x)\n");
    printf("4. ch(x) (гиперболический косинус)\n");
    printf("Функция: ");
    scanf("%d", &f_choice);

    if (f_choice < 1 || f_choice > 4) {
        printf("Ошибка: неверный номер функции!\n");
        return 1;
    }

    select_function(f_choice, &t_func, &r_func);

    if (mode == 1) {
        run_single_mode(t_func, r_func);
    } else {
        run_series_mode(t_func, r_func);
    }

    return 0;
}
