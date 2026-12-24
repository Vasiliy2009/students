#define _FILE_OFFSET_BITS 64
#include <dirent.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

#ifdef _WIN32
#include <windows.h>
#endif

#define MAX_PATH_LEN 1024
#define MAX_NAME_LEN 1024

typedef struct {
    char name[MAX_NAME_LEN];
    long long size;
} FileEntry;

static int read_input_line(char *dst, size_t cap) {
    size_t len = 0;
    int ch;
    int overflow = 0;

    while ((ch = getchar()) != '\n' && ch != EOF) {
        if (len + 1 < cap) {
            dst[len++] = (char)ch;
        } else {
            overflow = 1;
        }
    }
    dst[len] = '\0';

    if (len == 0 && ch == EOF) {
        return -1;
    }
    return overflow ? 0 : (int)len;
}

static int load_files(const char *dir_path, FileEntry **out, size_t *count) {
    DIR *dir = opendir(dir_path);
    if (!dir) {
        printf("Directory cannot be opened.\n");
        return 0;
    }

    size_t cap = 0;
    size_t dlen = strlen(dir_path);
    const char *sep = "";

    if (dlen > 0 && dir_path[dlen - 1] != '/' && dir_path[dlen - 1] != '\\') {
        sep = "/";
    }

    for (;;) {
        errno = 0;
        struct dirent *ent = readdir(dir);
        if (!ent) {
            int err = errno;
            closedir(dir);
#ifdef _WIN32
            if (err == ENOENT) err = 0;
#endif
            if (err != 0) {
                printf("Error while reading directory.\n");
                return 0;
            }
            return 1;
        }

        size_t nlen = strlen(ent->d_name);
        if (nlen >= MAX_NAME_LEN) {
            continue;
        }

        char full[MAX_PATH_LEN + MAX_NAME_LEN];
        snprintf(full, sizeof(full), "%s%s%s", dir_path, sep, ent->d_name);

#ifdef _WIN32
        struct _stat64 st;
        int rc = _stat64(full, &st);
#else
        struct stat st;
        int rc = stat(full, &st);
#endif
        if (rc != 0) {
            continue;
        }

        if (!S_ISREG(st.st_mode)) {
            continue;
        }

        if (*count == cap) {
            size_t ncap = cap == 0 ? 8 : cap * 2;
            FileEntry *tmp = realloc(*out, ncap * sizeof(FileEntry));
            if (!tmp) {
                printf("Memory allocation failed.\n");
                closedir(dir);
                return 0;
            }
            *out = tmp;
            cap = ncap;
        }

        strcpy((*out)[*count].name, ent->d_name);
        (*out)[*count].size = (long long)st.st_size;
        (*count)++;
    }
}

static void swap_entries(FileEntry *a, FileEntry *b) {
    FileEntry t = *a;
    *a = *b;
    *b = t;
}

static int should_swap(long long a, long long b, int asc) {
    return asc ? (a > b) : (a < b);
}

static void bubble_sort(FileEntry *arr, size_t n, int asc) {
    for (size_t i = 0; i + 1 < n; i++) {
        int moved = 0;
        for (size_t j = 0; j + 1 < n - i; j++) {
            if (should_swap(arr[j].size, arr[j + 1].size, asc)) {
                swap_entries(&arr[j], &arr[j + 1]);
                moved = 1;
            }
        }
        if (!moved) break;
    }
}

static void selection_sort(FileEntry *arr, size_t n, int asc) {
    for (size_t i = 0; i + 1 < n; i++) {
        size_t idx = i;
        for (size_t j = i + 1; j < n; j++) {
            if (should_swap(arr[idx].size, arr[j].size, asc)) {
                idx = j;
            }
        }
        if (idx != i) {
            swap_entries(&arr[i], &arr[idx]);
        }
    }
}

int main(void) {
    char path[MAX_PATH_LEN];
    FileEntry *files = NULL;
    size_t count = 0;

    printf("File Manager (sorting by size)\n");
    printf("Enter directory path: ");
    fflush(stdout);

    int r = read_input_line(path, sizeof(path));
    if (r <= 0 || path[0] == '\0') {
        printf("Invalid path.\n");
        return 1;
    }

    if (!load_files(path, &files, &count)) {
        free(files);
        return 1;
    }

    if (count == 0) {
        printf("No files found in the directory.\n");
        free(files);
        return 0;
    }

    FileEntry *copy = malloc(count * sizeof(FileEntry));
    if (!copy) {
        printf("Memory allocation failed.\n");
        free(files);
        return 1;
    }

    for (;;) {
        char cmd[16];
        printf("\n1 - Bubble ascending\n");
        printf("2 - Bubble descending\n");
        printf("3 - Selection ascending\n");
        printf("4 - Selection descending\n");
        printf("0 - Exit\n");
        printf("Select method: ");
        fflush(stdout);

        r = read_input_line(cmd, sizeof(cmd));
        if (r < 0) break;

        if (r == 1 && cmd[0] == '0') {
            break;
        }

        if (r != 1 || cmd[0] < '1' || cmd[0] > '4') {
            printf("Choose 1-4 or 0 to exit.\n");
            continue;
        }

        memcpy(copy, files, count * sizeof(FileEntry));

        int asc = (cmd[0] == '1' || cmd[0] == '3');

#ifdef _WIN32
        LARGE_INTEGER freq, t1, t2;
        QueryPerformanceFrequency(&freq);
        QueryPerformanceCounter(&t1);
#else
        clock_t t1 = clock();
#endif

        if (cmd[0] <= '2') {
            bubble_sort(copy, count, asc);
        } else {
            selection_sort(copy, count, asc);
        }

#ifdef _WIN32
        QueryPerformanceCounter(&t2);
        double seconds = (double)(t2.QuadPart - t1.QuadPart) / (double)freq.QuadPart;
#else
        clock_t t2 = clock();
        double seconds = (double)(t2 - t1) / CLOCKS_PER_SEC;
#endif

        printf("\nSorted files:\n");
        for (size_t i = 0; i < count; i++) {
            printf("%s - %lld bytes\n", copy[i].name, copy[i].size);
        }
        printf("Sorting time: %.6f seconds\n", seconds);
    }

    free(copy);
    free(files);
    return 0;
}