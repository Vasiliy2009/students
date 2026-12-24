#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>
#include <windows.h>

#define MAX_PATH_LEN 1024
#define MAX_NAME_LEN (MAX_PATH * 4 + 1)

typedef struct {
    char name[MAX_NAME_LEN];
    unsigned long long size;
} FileInfo;

int utf8_to_wide(const char *utf8, WCHAR **wide_out) {
    if (!utf8 || !wide_out) {
        return -1;
    }

    int wide_len = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, utf8, -1,
                                       NULL, 0);
    if (wide_len <= 0) {
        return -1;
    }

    WCHAR *wide = malloc((size_t)wide_len * sizeof(WCHAR));
    if (!wide) {
        return -1;
    }

    if (MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, utf8, -1,
                            wide, wide_len) == 0) {
        free(wide);
        return -1;
    }

    *wide_out = wide;
    return 0;
}

void sort_bubble(FileInfo *arr, size_t n, int ascending) {
    for (size_t i = 0; i + 1 < n; i++) {
        for (size_t j = 0; j + 1 < n - i; j++) {
            int swap = ascending ? (arr[j].size > arr[j + 1].size)
                                 : (arr[j].size < arr[j + 1].size);
            if (swap) {
                FileInfo tmp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = tmp;
            }
        }
    }
}

void sort_insertion(FileInfo *arr, size_t n, int ascending) {
    for (size_t i = 1; i < n; i++) {
        FileInfo key = arr[i];
        size_t j = i;
        while (j > 0 && (ascending ? (arr[j - 1].size > key.size)
                                   : (arr[j - 1].size < key.size))) {
            arr[j] = arr[j - 1];
            j--;
        }
        arr[j] = key;
    }
}

int scan_directory(const char *dir_path, FileInfo **out_files, size_t *out_count) {
    size_t len = strlen(dir_path);
    if (len == 0 || len + 3 >= MAX_PATH_LEN) {
        return -1;
    }

    WCHAR *dir_path_wide = NULL;
    if (utf8_to_wide(dir_path, &dir_path_wide) != 0) {
        return -1;
    }

    size_t wide_len = wcslen(dir_path_wide);
    WCHAR *search_path = malloc((wide_len + 3) * sizeof(WCHAR));
    if (!search_path) {
        free(dir_path_wide);
        return -1;
    }

    // Build a search mask such as L"C:\folder\*".
    memcpy(search_path, dir_path_wide, wide_len * sizeof(WCHAR));
    size_t pos = wide_len;
    if (dir_path_wide[wide_len - 1] != L'\\' && dir_path_wide[wide_len - 1] != L'/') {
        search_path[pos++] = L'\\';
    }
    search_path[pos++] = L'*';
    search_path[pos] = L'\0';
    free(dir_path_wide);

    WIN32_FIND_DATAW ffd;
    HANDLE hFind = FindFirstFileW(search_path, &ffd);
    free(search_path);
    if (hFind == INVALID_HANDLE_VALUE) {
        return -1;
    }

    size_t capacity = 32;
    size_t count = 0;
    FileInfo *files = malloc(capacity * sizeof(FileInfo));
    if (!files) {
        FindClose(hFind);
        return -1;
    }

    do {
        // Skip directories, including "." and "..".
        if (!(ffd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) {
            if (count >= capacity) {
                capacity *= 2;
                FileInfo *tmp = realloc(files, capacity * sizeof(FileInfo));
                if (!tmp) {
                    free(files);
                    FindClose(hFind);
                    return -1;
                }
                files = tmp;
            }

            int name_len = WideCharToMultiByte(CP_UTF8, WC_ERR_INVALID_CHARS,
                                               ffd.cFileName, -1,
                                               files[count].name, MAX_NAME_LEN,
                                               NULL, NULL);
            if (name_len == 0) {
                continue;
            }

            LARGE_INTEGER file_size;
            file_size.HighPart = ffd.nFileSizeHigh;
            file_size.LowPart = ffd.nFileSizeLow;
            files[count].size = (unsigned long long)file_size.QuadPart;

            count++;
        }
    } while (FindNextFileW(hFind, &ffd) != 0);

    FindClose(hFind);
    *out_files = files;
    *out_count = count;
    return 0;
}

double get_time_ms(void) {
    static LARGE_INTEGER freq = {0};
    if (freq.QuadPart == 0) {
        QueryPerformanceFrequency(&freq);
    }
    LARGE_INTEGER counter;
    QueryPerformanceCounter(&counter);
    return (double)counter.QuadPart * 1000.0 / (double)freq.QuadPart;
}

void read_line(char *buf, size_t size) {
    if (fgets(buf, (int)size, stdin)) {
        buf[strcspn(buf, "\r\n")] = '\0';
    }
}

void print_files(const FileInfo *files, size_t count, double elapsed_ms) {
    printf("\n%-45s | %15s\n", "File Name", "Size (bytes)");
    printf("----------------------------------------------+-----------------\n");
    for (size_t i = 0; i < count; i++) {
        printf("%-45s | %15llu\n", files[i].name, files[i].size);
    }
    printf("----------------------------------------------+-----------------\n");
    printf("Total files: %zu | Sort time: %.4f ms\n", count, elapsed_ms);
}

int main(void) {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    FileInfo *original_files = NULL;
    FileInfo *sorted_files = NULL;
    size_t file_count = 0;
    double last_sort_time = 0.0;

    char current_dir[MAX_PATH_LEN] = "";
    int sort_method = 1; // 1 - Bubble, 2 - Insertion
    int ascending = 1;   // 1 - Ascending, 0 - Descending

    while (1) {
        printf("\n=== FILE MANAGER ===\n");
        printf("Directory: %s\n", current_dir[0] ? current_dir : "[not selected]");
        printf("Method: %s | Order: %s\n",
               (sort_method == 1) ? "Bubble Sort" : "Insertion Sort",
               ascending ? "Ascending" : "Descending");
        printf("1. Enter directory path\n");
        printf("2. Choose sort method & order\n");
        printf("3. Sort and view files\n");
        printf("0. Exit\n");
        printf("Select action: ");

        char choice_buf[32];
        read_line(choice_buf, sizeof(choice_buf));
        int choice = atoi(choice_buf);

        if (choice == 0) {
            break;
        } else if (choice == 1) {
            printf("Enter directory path (e.g. C:\\Windows): ");
            char path_buf[MAX_PATH_LEN];
            read_line(path_buf, sizeof(path_buf));

            FileInfo *new_files = NULL;
            size_t new_count = 0;
            if (scan_directory(path_buf, &new_files, &new_count) == 0) {
                FileInfo *new_sorted = NULL;
                if (new_count > 0) {
                    new_sorted = malloc(new_count * sizeof(FileInfo));
                    if (!new_sorted) {
                        free(new_files);
                        printf("Error: Not enough memory.\n");
                        continue;
                    }
                }

                free(original_files);
                free(sorted_files);
                original_files = new_files;
                sorted_files = new_sorted;
                file_count = new_count;
                strcpy(current_dir, path_buf);
                printf("Loaded %zu files.\n", file_count);
            } else {
                printf("Error: Cannot open directory or access denied.\n");
            }
        } else if (choice == 2) {
            printf("Select method (1 - Bubble, 2 - Insertion): ");
            read_line(choice_buf, sizeof(choice_buf));
            int m = atoi(choice_buf);
            if (m == 1 || m == 2) {
                sort_method = m;
            } else {
                printf("Invalid method.\n");
            }

            printf("Select order (1 - Ascending, 0 - Descending): ");
            read_line(choice_buf, sizeof(choice_buf));
            int ord = atoi(choice_buf);
            if (ord == 0 || ord == 1) {
                ascending = ord;
            } else {
                printf("Invalid order.\n");
            }
        } else if (choice == 3) {
            if (!original_files) {
                printf("Please select a directory first.\n");
                continue;
            }
            if (file_count == 0) {
                printf("Directory has no files.\n");
                continue;
            }

            memcpy(sorted_files, original_files, file_count * sizeof(FileInfo));

            double start = get_time_ms();
            if (sort_method == 1) {
                sort_bubble(sorted_files, file_count, ascending);
            } else {
                sort_insertion(sorted_files, file_count, ascending);
            }
            double end = get_time_ms();
            last_sort_time = end - start;

            print_files(sorted_files, file_count, last_sort_time);
        } else {
            printf("Unknown command.\n");
        }
    }

    free(original_files);
    free(sorted_files);
    return 0;
}
