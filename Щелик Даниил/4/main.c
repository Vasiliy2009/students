#include <stdio.h>

#define BARCODE_LEN 4
#define MAX_ITEMS 10

typedef struct {
    char code[BARCODE_LEN];
    const char *title;
    int price;
    int discount;
} Item;

static const Item catalog[MAX_ITEMS] = {
    {{'1', '0', '5', '2'}, "Tea",     120, 10},
    {{'2', '4', '6', '8'}, "Coffee",  340, 25},
    {{'5', '5', '0', '1'}, "Sugar",    65,  5},
    {{'7', '0', '0', '9'}, "Chocolate", 95, 40}
};

static int catalog_size(void) {
    return (int)(sizeof(catalog) / sizeof(catalog[0]));
}

static int read_line(char *buf, int max_len) {
    int ch;
    int len = 0;

    while ((ch = getchar()) != '\n' && ch != EOF) {
        if (len < max_len - 1) {
            buf[len++] = (char)ch;
        }
    }
    buf[len] = '\0';

    if (ch == EOF && len == 0) {
        return -1;
    }
    return len;
}

static int valid_code(const char *s, int len) {
    if (len != BARCODE_LEN) return 0;
    for (int i = 0; i < BARCODE_LEN; i++) {
        if (s[i] < '0' || s[i] > '9') return 0;
    }
    return 1;
}

static int find_item(const char code[BARCODE_LEN]) {
    for (int i = 0; i < catalog_size(); i++) {
        int ok = 1;
        for (int j = 0; j < BARCODE_LEN; j++) {
            if (code[j] != catalog[i].code[j]) {
                ok = 0;
                break;
            }
        }
        if (ok) return i;
    }
    return -1;
}

static void show_receipt(const int qty[], int full_receipt) {
    long long total = 0;
    long long discount = 0;

    for (int i = 0; i < catalog_size(); i++) {
        if (qty[i] == 0) continue;

        long long sum = (long long)catalog[i].price * qty[i];

        if (full_receipt) {
            if (total == 0) {
                printf("\n%-15s | %10s | %8s | %12s\n",
                       "Product", "Price", "Quantity", "Total");
            }
            printf("%-15s | %10d | %8d | %12lld\n",
                   catalog[i].title, catalog[i].price, qty[i], sum);
        }

        total += sum;
        discount += sum * catalog[i].discount;
    }

    if (total == 0) {
        printf("The receipt is empty.\n");
        return;
    }

    long long discount_rub = (discount + 50) / 100;

    if (full_receipt) {
        printf("----------------------------------------------\n");
        printf("Total cost: %lld rub.\n", total);
        printf("Total discount: %lld rub.\n", discount_rub);
    }
    printf("Amount to pay: %lld rub.\n", total - discount_rub);
}

int main(void) {
    int qty[MAX_ITEMS] = {0};
    int scanned = -1;
    char buf[8];

    printf("Electronic cash register\n");
    printf("Catalog:\n");
    for (int i = 0; i < catalog_size(); i++) {
        printf("%.4s - %s\n", catalog[i].code, catalog[i].title);
    }

    for (;;) {
        printf("\nMenu:\n"
               "1 - Scan product\n"
               "2 - Show scanned product info\n"
               "3 - Add product to receipt\n"
               "4 - Build receipt\n"
               "5 - Calculate total amount\n"
               "0 - Exit\n"
               "Your choice: ");
        fflush(stdout);

        int len = read_line(buf, sizeof(buf));
        if (len == -1) return 0;

        if (len != 1) {
            printf("Enter a number from 0 to 5.\n");
            continue;
        }

        switch (buf[0]) {
        case '1':
            printf("Enter barcode (4 digits): ");
            fflush(stdout);
            len = read_line(buf, sizeof(buf));

            if (len == -1) return 0;

            if (!valid_code(buf, len)) {
                printf("Invalid barcode.\n");
                scanned = -1;
            } else {
                scanned = find_item(buf);
                if (scanned == -1)
                    printf("Product not found.\n");
                else
                    printf("Product scanned.\n");
            }
            break;

        case '2':
            if (scanned == -1) {
                printf("No product scanned.\n");
            } else {
                const Item *p = &catalog[scanned];
                printf("%.4s - %s, price %d rub., discount %d%%\n",
                       p->code, p->title, p->price, p->discount);
            }
            break;

        case '3':
            if (scanned == -1) {
                printf("Scan a product first.\n");
            } else {
                qty[scanned]++;
                scanned = -1;
                printf("Product added to receipt.\n");
            }
            break;

        case '4':
            show_receipt(qty, 1);
            break;

        case '5':
            show_receipt(qty, 0);
            break;

        case '0':
            return 0;

        default:
            printf("Enter a number from 0 to 5.\n");
        }
    }
}