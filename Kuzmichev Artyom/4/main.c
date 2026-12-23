/* ### Задание 4

Разработать программу «Электронная касса». Программа должна имитировать работу кассового аппарата по сканированию товаров и формированию чека за покупку.

Каждый товар идентифицируется штрих-кодом. Штрих-код хранится в виде массива из четырех символов. Каждый символ принимает значение от `0` до `9`.
Один и тот же товар может сканироваться несколько раз, но в чек информация о каждом товаре входит в виде «наименование — стоимость за единицу (для упрощения в рублях без копеек) — количество — общая стоимость за товар».
Чек состоит не менее чем из одной записи указанного вида. Чек дополнительно включает общую стоимость товаров в покупке, суммарную скидку и итоговую сумму к оплате (все в рублях).

Каждый товар описывается штрих-кодом, наименованием, стоимостью за единицу товара, скидкой в процентах от стоимости. Скидки устанавливаются на каждый товар независимо (в диапазоне от 1 до 50%).

Программа должна предоставлять следующие операции:

1. «сканировать» очередной товар;
2. вывести описание отсканированного товара;
3. добавить данные о товаре в чек;
4. сформировать чек за покупку;
5. рассчитать итоговую сумму к оплате. */

#include <stdio.h>
#include <stdlib.h>
#include "items.h"

void main(void) {
    char input[6]; // 4 байта на цифры, 1 - на \n и один - на \0
    int barcode;
    int count[10000] = {0};

    printf("Enter a barcode in the table below, and product will appear in your list.\nPressing ENTER without entering a code generates a receipt.\n\n");
    printf("%-7s\t%-50s\t%-5s\t%-8s\n", "Barcode", "Name", "Price", "Discount");

    while (1) {
        fgets(input, sizeof(input), stdin);
        
        if (input[0] == '\n')
            break;
        
        barcode = atoi(input); // строку в число
        count[barcode]++;
        struct ProductInfo info = products[barcode];
        printf("\033[1A\r\033[K%04d   \t%-50s\t%-5.0lf\t%-2.2lf%%    \tadded to receipt\n", barcode, info.name, info.price, info.discount * 100);
    }
    
    double totalPrice = 0.0;
    double totalDiscount = 0.0;

    printf("\n%-50s\t%-10s\t%-8s\t%-6s\t%-10s\n", "Item", "Price", "Discount", "Number", "Cost");
    for (int i = 0; i <= 9999; i++) {
        if (count[i]) {
            //наименование — стоимость за единицу (для упрощения в рублях без копеек) — количество — общая стоимость за товар
            struct ProductInfo info = products[i];

            totalPrice += info.price * count[i];
            totalDiscount += info.price * info.discount * count[i];
            printf("%-50s\t%-10.0lf\t%-2.2lf%%    \t%-6d\t%-10.0lf\n", info.name, info.price, info.discount * 100, count[i], info.price * (1 - info.discount) * count[i]);
        }
    }

    if (!totalPrice)
        printf("\033[1A\r\033[K\033[1A\r\033[K\033[1A\r\033[K\033[1A\r\033[KNo items - no receipt.");
    else {
        printf("\nTOTAL PRICE: %.0lf\n", totalPrice);
        printf("TOTAL DISCOUNT: %.0lf\n", totalDiscount);
        printf("AMOUNT DUE: %.0lf\n", totalPrice - totalDiscount);
    }
}