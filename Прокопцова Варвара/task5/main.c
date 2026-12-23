#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <windows.h>

#define MAX_FILES 1000
#define MAX_LEN 260

struct FileInfo {
    char name[MAX_LEN];
    long long size;
};

int get_files(char dir[], struct FileInfo files[]) {
    char path[MAX_LEN];
    strcpy(path, dir);
    strcat(path, "\\*");

    WIN32_FIND_DATA fd;
    HANDLE h = FindFirstFile(path, &fd);

    if (h == INVALID_HANDLE_VALUE) {
        return -1;
    }

    int count = 0;
    do {
        if (!(fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) {
            if (count < MAX_FILES) {
                strcpy(files[count].name, fd.cFileName);
                files[count].size = ((long long)fd.nFileSizeHigh << 32) + fd.nFileSizeLow;
                count++;
            }
        }
    } while (FindNextFile(h, &fd) != 0);

    FindClose(h);
    return count;
}

void copy_list(struct FileInfo to[], struct FileInfo from[], int n) {
    for (int i = 0; i < n; i++) {
        to[i] = from[i];
    }
}

void show_files(struct FileInfo files[], int n) {
    if (n == 0) {
        printf("Файлов нет.\n");
        return;
    }
    printf("\n%-35s | %s\n", "Имя файла", "Размер (байт)");
    printf("-----------------------------------------------------\n");
    for (int i = 0; i < n; i++) {
        printf("%-35s | %lld\n", files[i].name, files[i].size);
    }
    printf("-----------------------------------------------------\n");
}

// Сортировка пузырьком
void bubble_sort(struct FileInfo a[], int n, int asc) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            int swap = 0;
            if (asc == 1 && a[j].size > a[j + 1].size) swap = 1;
            if (asc == 0 && a[j].size < a[j + 1].size) swap = 1;

            if (swap) {
                struct FileInfo tmp = a[j];
                a[j] = a[j + 1];
                a[j + 1] = tmp;
            }
        }
    }
}

// Сортировка выбором
void selection_sort(struct FileInfo a[], int n, int asc) {
    for (int i = 0; i < n - 1; i++) {
        int idx = i;
        for (int j = i + 1; j < n; j++) {
            if (asc == 1 && a[j].size < a[idx].size) idx = j;
            if (asc == 0 && a[j].size > a[idx].size) idx = j;
        }
        if (idx != i) {
            struct FileInfo tmp = a[i];
            a[i] = a[idx];
            a[idx] = tmp;
        }
    }
}

// Сортировка вставками
void insertion_sort(struct FileInfo a[], int n, int asc) {
    for (int i = 1; i < n; i++) {
        struct FileInfo key = a[i];
        int j = i - 1;
        while (j >= 0 && ((asc == 1 && a[j].size > key.size) || (asc == 0 && a[j].size < key.size))) {
            a[j + 1] = a[j];
            j--;
        }
        a[j + 1] = key;
    }
}

// Быстрая сортировка
void quick_sort(struct FileInfo a[], int left, int right, int asc) {
    if (left >= right) return;

    long long mid = a[(left + right) / 2].size;
    int i = left;
    int j = right;

    while (i <= j) {
        if (asc == 1) {
            while (a[i].size < mid) i++;
            while (a[j].size > mid) j--;
        } else {
            while (a[i].size > mid) i++;
            while (a[j].size < mid) j--;
        }

        if (i <= j) {
            struct FileInfo tmp = a[i];
            a[i] = a[j];
            a[j] = tmp;
            i++;
            j--;
        }
    }

    if (left < j) quick_sort(a, left, j, asc);
    if (i < right) quick_sort(a, i, right, asc);
}

int main() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    char dir[MAX_LEN];
    struct FileInfo raw_files[MAX_FILES];
    struct FileInfo files[MAX_FILES];
    int n = 0;
    int loaded = 0;
    int cmd;

    while (1) {
        printf("\n ФАЙЛОВЫЙ МЕНЕДЖЕР\n");
        if (loaded) {
            printf("Папка: %s (файлов: %d)\n", dir, n);
        } else {
            printf("Папка не выбрана\n");
        }

        printf("1. Ввести путь до каталога\n");
        printf("2. Выбрать метод сортировки\n");
        printf("3. Показать отсортированный список\n");
        printf("0. Выход\n");
        printf("Выбор: ");
        scanf("%d", &cmd);
        getchar();

        if (cmd == 1) {
            printf("Путь до папки: ");
            fgets(dir, MAX_LEN, stdin);
            int len = strlen(dir);
            if (len > 0 && dir[len - 1] == '\n') {
                dir[len - 1] = '\0';
            }

            n = get_files(dir, raw_files);
            if (n < 0) {
                printf("Ошибка открытия папки!\n");
                loaded = 0;
            } else {
                loaded = 1;
                copy_list(files, raw_files, n);
                printf("Готово. Найдено файлов: %d\n", n);
            }

        } else if (cmd == 2) {
            if (!loaded) {
                printf("Сначала выберите папку!\n");
                continue;
            }
            if (n == 0) {
                printf("Папка пуста.\n");
                continue;
            }

            int method, asc;
            printf("Метод (1-пузырек, 2-выбором, 3-вставками, 4-быстрая): ");
            scanf("%d", &method);
            printf("Порядок (1-по возрастанию, 0-по убыванию): ");
            scanf("%d", &asc);

            if (method < 1 || method > 4 || (asc != 0 && asc != 1)) {
                printf("Неверный ввод!\n");
                continue;
            }

            copy_list(files, raw_files, n);

            clock_t t1 = clock();
            if (method == 1) bubble_sort(files, n, asc);
            else if (method == 2) selection_sort(files, n, asc);
            else if (method == 3) insertion_sort(files, n, asc);
            else if (method == 4) quick_sort(files, 0, n - 1, asc);
            clock_t t2 = clock();

            double sec = (double)(t2 - t1) / CLOCKS_PER_SEC;
            printf("Отсортировано за %.6f сек.\n", sec);

        } else if (cmd == 3) {
            if (!loaded) {
                printf("Сначала выберите папку!\n");
            } else {
                show_files(files, n);
            }

        } else if (cmd == 0) {
            break;
        } else {
            printf("Нет такого пункта.\n");
        }
    }

    return 0;
}
