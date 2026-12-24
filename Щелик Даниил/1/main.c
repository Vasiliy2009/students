#include <stdio.h>

int main(void) {
    double h, w, d;

    printf("Enter h w d: ");
    if (scanf("%lf %lf %lf", &h, &w, &d) != 3) {
        return 1;
    }

    double rho_dvp = 0.85;
    double rho_dsp = 0.65;
    double rho_wood = 0.70;

    double t_dvp = 0.5;
    double t_dsp = 1.5;
    double t_wood = 1.0;

    double v_back = h * w * t_dvp;
    double v_sides = 2.0 * h * d * t_dsp;
    double v_top_bottom = 2.0 * w * d * t_dsp;
    double v_doors = h * w * t_wood;

    int shelves = (int)(h / 40.0);
    if (shelves > 0 && (int)h % 40 == 0) {
        shelves -= 1;
    }
    double v_shelves = shelves * w * d * t_dsp;

    double v_dsp_total = v_sides + v_top_bottom + v_shelves;
    double mass_kg = (v_back * rho_dvp + v_dsp_total * rho_dsp + v_doors * rho_wood) / 1000.0;

    printf("Shelves: %d\n", shelves);
    printf("Mass: %.2f kg\n", mass_kg);

    return 0;
}