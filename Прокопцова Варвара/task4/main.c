#include <stdio.h>
#include <string.h>
#include <windows.h>

#define N 6

int main() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    // База товаров в виде обычных массивов
    char barcodes[N][5] = {"1001", "1002", "1003", "1004", "1005", "1006"};
    char names[N][40] = {
        "Молоко 1л",
        "Хлеб бородинский",
        "Сыр Российский",
        "Кофе зерновой",
        "Шоколад молочный",
        "Яблоки 1кг"
    };
    int prices[N] = {90, 50, 320, 650, 110, 140};
    int discounts[N] = {10, 5, 15, 20, 25, 8};

    int count[N] = {0}; // Сколько штук каждого товара добавили в чек
    int current = -1;   // Индекс последнего отсканированного товара
    int choice;

    while (1) {
        printf("\n ЭЛЕКТРОННАЯ КАССА \n");
        printf("Штрих-коды: ");
        for (int i = 0; i < N; i++) {
            printf("%s (%s) ", barcodes[i], names[i]);
        }

        printf("\n\n1. Сканировать товар\n");
        printf("2. Вывести описание товара\n");
        printf("3. Добавить товар в чек\n");
        printf("4. Сформировать чек и рассчитать итог\n");
        printf("Выбор: ");
        scanf("%d", &choice);

        if (choice == 1) {
            char code[10];
            printf("Введите штрих-код (4 цифры): ");
            scanf("%s", code);

            int found = -1;
            for (int i = 0; i < N; i++) {
                if (strcmp(barcodes[i], code) == 0) {
                    found = i;
                    break;
                }
            }

            if (found != -1) {
                current = found;
                printf("Отсканировано: %s\n", names[current]);
            } else {
                printf("Товар не найден!\n");
            }

        } else if (choice == 2) {
            if (current == -1) {
                printf("Сначала отсканируйте товар!\n");
            } else {
                printf("\n Штрих-код: %s\n", barcodes[current]);
                printf("Название: %s\n", names[current]);
                printf("Цена: %d руб.\n", prices[current]);
                printf("Скидка: %d%%\n", discounts[current]);
            }

        } else if (choice == 3) {
            if (current == -1) {
                printf("Сначала отсканируйте товар!\n");
            } else {
                count[current]++;
                printf("Товар добавлен в чек (всего: %d шт.)\n", count[current]);
            }

        } else if (choice == 4) {
            int empty = 1;
            for (int i = 0; i < N; i++) {
                if (count[i] > 0) {
                    empty = 0;
                    break;
                }
            }

            if (empty) {
                printf("Чек пустой! Добавьте хотя бы один товар.\n");
                continue;
            }

            int total_sum = 0;
            int total_disc = 0;

            printf("\n ЧЕК \n");
            for (int i = 0; i < N; i++) {
                if (count[i] > 0) {
                    int item_sum = prices[i] * count[i];
                    int item_disc = item_sum * discounts[i] / 100;

                    total_sum += item_sum;
                    total_disc += item_disc;

                    printf("%s - %d руб. - %d шт. - %d руб.\n",
                           names[i], prices[i], count[i], item_sum);
                }
            }

            printf("---------------------------\n");
            printf("Общая стоимость: %d руб.\n", total_sum);
            printf("Суммарная скидка: %d руб.\n", total_disc);
            printf("Итого к оплате: %d руб.\n", total_sum - total_disc);
            break;

        } else {
            printf("Неверный пункт меню!\n");
        }
    }

    return 0;
}
