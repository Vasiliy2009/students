#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>

int main() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    int mode;
    printf("Выберите режим игры:\n");
    printf("1 — Компьютер загадывает число, вы угадываете\n");
    printf("2 — Вы загадываете число, компьютер угадывает\n");
    printf("Ваш выбор (1 или 2): ");
    scanf("%d", &mode);

    if (mode == 1) {
        // Режим 1: угадывает пользователь
        srand((unsigned int)time(NULL));
        int secret = rand() % 1000 + 1;
        int guess = 0;
        int attempts = 0;

        printf("\n Компьютер загадал число от 1 до 1000. Попробуйте угадать!\n");

        while (guess != secret) {
            printf("Введите вашу отгадку: ");
            scanf("%d", &guess);
            attempts++;

            if (guess < secret) {
                printf("Загаданное число больше\n");
            } else if (guess > secret) {
                printf("Загаданное число меньше\n");
            } else {
                printf("Угадали! Количество попыток: %d\n", attempts);
            }
        }

    } else if (mode == 2) {
        // Режим 2: угадывает программа (бинарный поиск)
        int user_secret;
        printf("\n Загадайте и введите число от 1 до 1000: ");
        scanf("%d", &user_secret);

        if (user_secret < 1 || user_secret > 1000) {
            printf("Ошибка: число должно быть в диапазоне от 1 до 1000!\n");
            return 1;
        }

        int low = 1;
        int high = 1000;
        int attempts = 0;
        char answer = ' ';

        printf("\n Отвечайте на попытки программы символами:\n");
        printf("  >  если ваше число БОЛЬШЕ предложенного\n");
        printf("  <  если ваше число МЕНЬШЕ предложенного\n");
        printf("  =  если программа УГАДАЛА\n\n");

        while (answer != '=') {
            if (low > high) {
                printf("Кажется, вы где-то ошиблись в подсказках! Диапазон исчерпан.\n");
                break;
            }

            int guess = low + (high - low) / 2;  // Бинарный поиск, на каждом шаге отбрасываем половину чисел
            attempts++;

            printf("Попытка #%d. Это число %d? (>, <, =): ", attempts, guess);
            scanf(" %c", &answer); // Пробел перед %c нужен, чтобы пропустить нажатие Enter

            if (answer == '>') {
                low = guess + 1;
            } else if (answer == '<') {
                high = guess - 1;
            } else if (answer == '=') {
                printf("Программа угадала число %d! Количество попыток: %d\n", guess, attempts);
            } else {
                printf("Пожалуйста, введите только один из символов: >, < или =\n");
                attempts--; // Не засчитываем некорректный ввод за попытку
            }
        }

    } else {
        printf("Ошибка: нужно выбрать 1 или 2.\n");
    }

    return 0;
}
