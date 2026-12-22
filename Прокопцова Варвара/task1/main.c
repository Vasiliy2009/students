#include <stdio.h>
#include <windows.h>

int main() {
    SetConsoleOutputCP(65001);

    double h, w, d;
    double rho_dsp, rho_dvp, rho_wood;

    printf("Введите высоту h (от 180 до 220 см): ");
    scanf("%lf", &h);
    printf("Введите ширину w (от 80 до 120 см): ");
    scanf("%lf", &w);
    printf("Введите глубину d (от 50 до 90 см): ");
    scanf("%lf", &d);

    if (h < 180 || h > 220 || w < 80 || w > 120 || d < 50 || d > 90) {
        printf("Ошибка: размеры выходят за допустимые пределы!\n");
        return 1;
    }

    printf("Введите плотность ДСП (г/см^3): ");
    scanf("%lf", &rho_dsp);
    printf("Введите плотность ДВП (г/см^3): ");
    scanf("%lf", &rho_dvp);
    printf("Введите плотность дерева (г/см^3): ");
    scanf("%lf", &rho_wood);

    double t_dvp = 0.5;
    double t_dsp = 1.5;
    double t_wood = 1.0;

    double v_back = h * w * t_dvp;

    double h_side = h - 2 * t_dsp;
    double v_sides = 2 * (h_side * d * t_dsp);

    double v_covers = 2 * (w * d * t_dsp);

    double v_doors = h * w * t_wood;

    int num_shelves = (int)(h_side / 40.0);
    if ((int)h_side % 40 == 0 && num_shelves > 0) {
        num_shelves--;
    }
    double w_shelf = w - 2 * t_dsp;
    double v_shelves = num_shelves * (w_shelf * d * t_dsp);

    double total_v_dsp = v_sides + v_covers + v_shelves;

    double mass_grams = v_back * rho_dvp + total_v_dsp * rho_dsp + v_doors * rho_wood;
    double mass_kg = mass_grams / 1000.0;

    printf("\n Количество внутренних полок: %d\n", num_shelves);
    printf("Общая масса шкафа: %.2f кг\n", mass_kg);

    return 0;
}
