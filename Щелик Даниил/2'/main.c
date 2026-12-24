#include <stdio.h>
#include <wchar.h>
#include <windows.h>

int main(void) {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    wchar_t c;
    int words = 0, numbers = 0;
    int in_word = 0, in_number = 0;

    printf("Введите строку:\n");

    while ((c = getwchar()) != L'\n' && c != WEOF) {
        int is_letter =
            (c >= L'A' && c <= L'Z') || (c >= L'a' && c <= L'z') ||
            (c >= L'А' && c <= L'Я') || (c >= L'а' && c <= L'я') ||
            c == L'Ё' || c == L'ё';

        if (is_letter) {
            if (!in_word) words++;
            in_word = 1;
            in_number = 0;
        } else if (c >= L'0' && c <= L'9') {
            if (!in_number) numbers++;
            in_number = 1;
            in_word = 0;
        } else {
            in_word = 0;
            in_number = 0;
        }
    }

    printf("Количество слов: %d\n", words);
    printf("Количество чисел: %d\n", numbers);

    return 0;
}