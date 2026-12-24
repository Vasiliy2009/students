#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <windows.h>

#define TERM_LIMIT 1000
#define DEG_LIMIT (2 * TERM_LIMIT + 10)
#define EPS_LIMIT 1e-6
#define PI_VAL 3.14159265358979323846

typedef double (*FuncPtr)(double);
typedef int (*CheckPtr)(double);

typedef struct {
    char label[24];
    FuncPtr reference;
    CheckPtr valid_point;
} FunctionEntry;

static double series_table[16][DEG_LIMIT + 1];
static FunctionEntry registry[16];

static double ref_sin(double x)  { return sin(x); }
static double ref_cos(double x)  { return cos(x); }
static double ref_tan(double x)  { return tan(x); }
static double ref_sec(double x)  { return 1.0 / cos(x); }
static double ref_asin(double x) { return asin(x); }
static double ref_acos(double x) { return acos(x); }
static double ref_atan(double x) { return atan(x); }
static double ref_acot(double x) { return atan2(1.0, x); }
static double ref_sinh(double x) { return sinh(x); }
static double ref_cosh(double x) { return cosh(x); }
static double ref_tanh(double x) { return tanh(x); }
static double ref_sech(double x) { return 1.0 / cosh(x); }
static double ref_asinh(double x) { return asinh(x); }
static double ref_atanh(double x) { return atanh(x); }
static double ref_exp(double x)  { return exp(x); }
static double ref_ln1p(double x) { return log1p(x); }

static int ok_any(double x) {
    return isfinite(x);
}
static int ok_trig(double x) {
    return isfinite(x) && fabs(x) < PI_VAL / 2.0;
}
static int ok_unit_closed(double x) {
    return isfinite(x) && fabs(x) <= 1.0;
}
static int ok_unit_open(double x) {
    return isfinite(x) && fabs(x) < 1.0;
}
static int ok_ln1p(double x) {
    return isfinite(x) && x > -1.0 && x <= 1.0;
}

static void build_tables(void) {
    int n, k;

    /* sin */
    series_table[0][1] = 1.0;
    for (n = 2; n <= DEG_LIMIT; n++)
        series_table[0][n] = -series_table[0][n - 2] / (n * (n - 1));

    /* cos */
    series_table[1][0] = 1.0;
    for (n = 2; n <= DEG_LIMIT; n++)
        series_table[1][n] = -series_table[1][n - 2] / (n * (n - 1));

    /* tan: y' = 1 + y^2 */
    for (n = 0; n < DEG_LIMIT; n++) {
        double s = (n == 0) ? 1.0 : 0.0;
        for (k = 0; k <= n; k++)
            s += series_table[2][k] * series_table[2][n - k];
        series_table[2][n + 1] = s / (n + 1);
    }

    /* sec: y' = y * tan */
    series_table[3][0] = 1.0;
    for (n = 0; n < DEG_LIMIT; n++) {
        double s = 0.0;
        for (k = 0; k <= n; k++)
            s += series_table[3][k] * series_table[2][n - k];
        series_table[3][n + 1] = s / (n + 1);
    }

    /* asin */
    series_table[4][1] = 1.0;
    for (n = 3; n <= DEG_LIMIT; n += 2)
        series_table[4][n] = series_table[4][n - 2]
            * (double)((n - 2) * (n - 2)) / ((n - 1) * n);

    /* acos = pi/2 - asin */
    series_table[5][0] = PI_VAL / 2.0;
    for (n = 1; n <= DEG_LIMIT; n++)
        series_table[5][n] = -series_table[4][n];

    /* atan */
    series_table[6][1] = 1.0;
    for (n = 3; n <= DEG_LIMIT; n += 2)
        series_table[6][n] = -series_table[6][n - 2] * (n - 2.0) / n;

    /* acot = pi/2 - atan */
    series_table[7][0] = PI_VAL / 2.0;
    for (n = 1; n <= DEG_LIMIT; n++)
        series_table[7][n] = -series_table[6][n];

    /* sinh */
    series_table[8][1] = 1.0;
    for (n = 2; n <= DEG_LIMIT; n++)
        series_table[8][n] = series_table[8][n - 2] / (n * (n - 1));

    /* cosh */
    series_table[9][0] = 1.0;
    for (n = 2; n <= DEG_LIMIT; n++)
        series_table[9][n] = series_table[9][n - 2] / (n * (n - 1));

    /* tanh: y' = 1 - y^2 */
    for (n = 0; n < DEG_LIMIT; n++) {
        double s = (n == 0) ? 1.0 : 0.0;
        for (k = 0; k <= n; k++)
            s -= series_table[10][k] * series_table[10][n - k];
        series_table[10][n + 1] = s / (n + 1);
    }

    /* sech: y' = -sech * tanh */
    series_table[11][0] = 1.0;
    for (n = 0; n < DEG_LIMIT; n++) {
        double s = 0.0;
        for (k = 0; k <= n; k++)
            s -= series_table[11][k] * series_table[10][n - k];
        series_table[11][n + 1] = s / (n + 1);
    }

    /* asinh */
    series_table[12][1] = 1.0;
    for (n = 3; n <= DEG_LIMIT; n += 2)
        series_table[12][n] = -series_table[12][n - 2]
            * (double)((n - 2) * (n - 2)) / ((n - 1) * n);

    /* atanh */
    for (n = 1; n <= DEG_LIMIT; n += 2)
        series_table[13][n] = 1.0 / n;

    /* exp */
    series_table[14][0] = 1.0;
    for (n = 1; n <= DEG_LIMIT; n++)
        series_table[14][n] = series_table[14][n - 1] / n;

    /* ln(1+x) */
    for (n = 1; n <= DEG_LIMIT; n++)
        series_table[15][n] = (n % 2 == 1 ? 1.0 : -1.0) / n;
}

static void build_registry(void) {
    static const char *labels[16] = {
        "sin", "cos", "tan", "sec",
        "asin", "acos", "atan", "acot",
        "sinh", "cosh", "tanh", "sech",
        "asinh", "atanh", "exp", "ln(1+x)"
    };
    static FuncPtr refs[16] = {
        ref_sin, ref_cos, ref_tan, ref_sec,
        ref_asin, ref_acos, ref_atan, ref_acot,
        ref_sinh, ref_cosh, ref_tanh, ref_sech,
        ref_asinh, ref_atanh, ref_exp, ref_ln1p
    };
    static CheckPtr checks[16] = {
        ok_any, ok_any, ok_trig, ok_trig,
        ok_unit_closed, ok_unit_closed,
        ok_unit_closed, ok_unit_closed,
        ok_any, ok_any, ok_trig, ok_trig,
        ok_unit_closed, ok_unit_open, ok_any, ok_ln1p
    };

    for (int i = 0; i < 16; i++) {
        strcpy(registry[i].label, labels[i]);
        registry[i].reference = refs[i];
        registry[i].valid_point = checks[i];
    }
}

static double evaluate_series(int idx, double x, int terms) {
    double acc = 0.0;
    double pw = 1.0;
    int used = 0;

    for (int n = 0; n <= DEG_LIMIT && used < terms; n++) {
        double c = series_table[idx][n];
        if (c != 0.0) {
            acc += c * pw;
            used++;
        }
        pw *= x;
    }
    return acc;
}

static void run_single(void) {
    int idx, max_n;
    double x, eps;

    printf("\nСписок функций:\n");
    for (int i = 0; i < 16; i++)
        printf("%2d) %s\n", i + 1, registry[i].label);

    printf("Введите номер функции: ");
    if (scanf("%d", &idx) != 1 || idx < 1 || idx > 16) {
        printf("Неверный номер.\n");
        return;
    }

    printf("Введите точку x: ");
    if (scanf("%lf", &x) != 1 || !isfinite(x)) {
        printf("Неверное x.\n");
        return;
    }

    if (!registry[idx - 1].valid_point(x)) {
        printf("Точка вне области сходимости ряда.\n");
        return;
    }

    printf("Введите точность (>= 1e-6): ");
    if (scanf("%lf", &eps) != 1 || !isfinite(eps) || eps < EPS_LIMIT) {
        printf("Неверная точность.\n");
        return;
    }

    printf("Введите число слагаемых (1-1000): ");
    if (scanf("%d", &max_n) != 1 || max_n < 1 || max_n > TERM_LIMIT) {
        printf("Неверное число слагаемых.\n");
        return;
    }

    double exact = registry[idx - 1].reference(x);
    double approx = 0.0, pw = 1.0;
    int used = 0, achieved = 0;

    for (int n = 0; n <= DEG_LIMIT && used < max_n; n++) {
        if (series_table[idx - 1][n] != 0.0) {
            approx += series_table[idx - 1][n] * pw;
            used++;
            if (fabs(exact - approx) <= eps) {
                achieved = 1;
                break;
            }
        }
        pw *= x;
    }

    printf("\nФункция: %s\n", registry[idx - 1].label);
    printf("Эталон:     %.12lf\n", exact);
    printf("Оценка:     %.12lf\n", approx);
    printf("Разница:    %.12lf\n", fabs(exact - approx));
    printf("Слагаемых:  %d\n", used);
    printf("Точность %s.\n", achieved ? "достигнута" : "не достигнута");
}

static void run_series(void) {
    int idx, n_max;
    double x;

    printf("\nСписок функций:\n");
    for (int i = 0; i < 16; i++)
        printf("%2d) %s\n", i + 1, registry[i].label);

    printf("Введите номер функции: ");
    if (scanf("%d", &idx) != 1 || idx < 1 || idx > 16) {
        printf("Неверный номер.\n");
        return;
    }

    printf("Введите точку x: ");
    if (scanf("%lf", &x) != 1 || !isfinite(x)) {
        printf("Неверное x.\n");
        return;
    }

    if (!registry[idx - 1].valid_point(x)) {
        printf("Точка вне области сходимости ряда.\n");
        return;
    }

    printf("Введите число экспериментов (1-25): ");
    if (scanf("%d", &n_max) != 1 || n_max < 1 || n_max > 25) {
        printf("Неверное количество.\n");
        return;
    }

    double exact = registry[idx - 1].reference(x);
    printf("\nЭталон: %.12lf\n\n", exact);
    printf("%-10s %-20s %-20s\n", "N", "Оценка", "Разница");

    for (int i = 1; i <= n_max; i++) {
        double approx = evaluate_series(idx - 1, x, i);
        printf("%-10d %-20.12lf %-20.12lf\n",
               i, approx, fabs(exact - approx));
    }
}

int main(void) {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    build_tables();
    build_registry();

    int mode;
    printf("Режимы работы:\n");
    printf("1 - однократный расчёт\n");
    printf("2 - серийный эксперимент\n");
    printf("Выберите режим: ");

    if (scanf("%d", &mode) != 1) {
        printf("Ошибка ввода.\n");
        return 1;
    }

    if (mode == 1) {
        run_single();
    } else if (mode == 2) {
        run_series();
    } else {
        printf("Такого режима нет.\n");
    }

    return 0;
}