#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>

int main(void) {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    int n;
    printf("Введите длину числа n (от 2 до 5): ");
    if (scanf("%d", &n) != 1) {
        return 1;
    }

    if (n < 2 || n > 5) {
        printf("Ошибка: n должно быть от 2 до 5!\n");
        return 1;
    }

    srand((unsigned int)time(NULL));
    int secret[5];

    // Загадываем n неповторяющихся цифр
    for (int i = 0; i < n; i++) {
        int d, repeat;
        do {
            repeat = 0;
            d = rand() % 10;
            if (i == 0 && d == 0) {
                repeat = 1;
            }
            for (int j = 0; j < i; j++) {
                if (secret[j] == d) {
                    repeat = 1;
                }
            }
        } while (repeat == 1);

        secret[i] = d;
    }

    printf("Число загадано. Попробуйте отгадать!\n");

    int attempts = 0;
    int bulls = 0;

    while (bulls < n) {
        int num;
        printf("\nВведите %d-значное число: ", n);
        if (scanf("%d", &num) != 1) {
            return 1;
        }

        int guess[5];
        int temp = num;
        int digits = 0;

        while (temp > 0 && digits < 5) {
            digits++;
            temp = temp / 10;
        }

        if (digits != n || num < 0) {
            printf("Ошибка: нужно ввести %d-значное число!\n", n);
            continue;
        }

        temp = num;
        for (int i = n - 1; i >= 0; i--) {
            guess[i] = temp % 10;
            temp = temp / 10;
        }

        int has_duplicates = 0;
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                if (guess[i] == guess[j]) {
                    has_duplicates = 1;
                }
            }
        }

        if (has_duplicates) {
            printf("Ошибка: цифры не должны повторяться!\n");
            continue;
        }

        attempts++;
        bulls = 0;
        int cows = 0;

        // Помечаем использованные цифры
        int used_secret[5] = {0};
        int used_guess[5] = {0};

        // Сначала считаем быков
        for (int i = 0; i < n; i++) {
            if (guess[i] == secret[i]) {
                bulls++;
                used_secret[i] = 1;
                used_guess[i] = 1;
            }
        }

        // Затем считаем коров среди оставшихся
        for (int i = 0; i < n; i++) {
            if (!used_guess[i]) {
                for (int j = 0; j < n; j++) {
                    if (!used_secret[j] && guess[i] == secret[j]) {
                        cows++;
                        used_secret[j] = 1;
                        break;
                    }
                }
            }
        }

        if (bulls == n) {
            printf("Угадали! Попыток: %d\n", attempts);
        } else {
            printf("Быки: %d, Коровы: %d\n", bulls, cows);
        }
    }

    return 0;
}