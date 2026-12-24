#include <ctype.h>
#include <stdio.h>
#include <string.h>

#define PRODUCT_COUNT 15

struct product {
    char barcode[5];
    char name[25];
    int price;
    int discount;
};

struct product catalog[PRODUCT_COUNT] = {
    {"1001", "Milk 1L", 85, 5},
    {"1002", "White Bread", 45, 10},
    {"1003", "Eggs 10pcs", 120, 8},
    {"1004", "Butter 200g", 190, 15},
    {"1005", "Cheddar Cheese", 250, 20},
    {"1006", "Apples 1kg", 110, 12},
    {"1007", "Bananas 1kg", 130, 5},
    {"1008", "Chicken Breast 1kg", 340, 25},
    {"1009", "Pasta 500g", 75, 10},
    {"1010", "Rice 1kg", 95, 7},
    {"1011", "Tomatoes 1kg", 180, 15},
    {"1012", "Potatoes 1kg", 50, 30},
    {"1013", "Orange Juice 1L", 140, 18},
    {"1014", "Coffee Beans 250g", 450, 40},
    {"1015", "Dark Chocolate", 115, 50}
};

int counts[PRODUCT_COUNT];

#define MENU_ERROR -1
#define MENU_EOF -2

int get_menu_choice(int min_choice, int max_choice) {
    int first_char = getchar();

    if (first_char == EOF) {
        return MENU_EOF;
    }

    if (first_char == '\n') {
        return MENU_ERROR;
    }

    int next_char = getchar();
    if (next_char != '\n' && next_char != EOF) {
        while (next_char != '\n' && next_char != EOF) {
            next_char = getchar();
        }
        return MENU_ERROR;
    }

    int choice = first_char - '0';
    if (choice >= min_choice && choice <= max_choice) {
        return choice;
    }

    return MENU_ERROR;
}

int read_barcode(char barcode[5]) {
    int count = 0;
    int valid = 1;
    int ch;

    while ((ch = getchar()) != '\n' && ch != EOF) {
        if (count < 4) {
            if (!isdigit((unsigned char)ch)) {
                valid = 0;
            }
            barcode[count] = (char)ch;
        }
        count++;
    }

    if (count != 4 || !valid) {
        return 0;
    }

    barcode[4] = '\0';
    return 1;
}

int scan(void) {
    char input_code[5];
    printf("Enter 4-digit barcode: ");

    if (!read_barcode(input_code)) {
        printf("Error: Barcode must consist of exactly 4 digits!\n");
        return -1;
    }

    for (int i = 0; i < PRODUCT_COUNT; i++) {
        if (strcmp(input_code, catalog[i].barcode) == 0) {
            printf("Item scanned: %s\n", catalog[i].name);
            return i;
        }
    }

    printf("Error: no such item exists.\n");
    return -1;
}

void print_item(int position) {
    if (position < 0) {
        printf("Error: no item scanned yet.\n");
        return;
    }

    printf("\n--- SCANNED ITEM INFO ---\n");
    printf("%-12s %s\n", "Barcode:", catalog[position].barcode);
    printf("%-12s %s\n", "Name:", catalog[position].name);
    printf("%-12s %d RUB\n", "Unit price:", catalog[position].price);
    printf("%-12s %d%%\n", "Discount:", catalog[position].discount);
    printf("-------------------------\n");
}

void add_item(int position) {
    if (position < 0) {
        printf("Error: no item scanned yet.\n");
        return;
    }

    counts[position]++;
    printf("Item '%s' added to receipt (Qty: %d).\n", catalog[position].name, counts[position]);
}

int calculate_totals(int *total_cost, int *total_discount, int *final_amount) {
    int has_items = 0;
    *total_cost = 0;
    *total_discount = 0;

    for (int i = 0; i < PRODUCT_COUNT; i++) {
        if (counts[i] == 0) {
            continue;
        }

        has_items = 1;
        int item_cost = catalog[i].price * counts[i];
        int item_discount = (item_cost * catalog[i].discount) / 100;

        *total_cost += item_cost;
        *total_discount += item_discount;
    }

    *final_amount = *total_cost - *total_discount;
    return has_items;
}

void print_sum(void) {
    int total_cost, total_discount, final_amount;

    if (!calculate_totals(&total_cost, &total_discount, &final_amount)) {
        printf("Receipt is empty. Please add at least one item.\n");
        return;
    }

    printf("\n--- TOTAL SUMMARY ---\n");
    printf("%-18s %d RUB\n", "Total cost:", total_cost);
    printf("%-18s %d RUB\n", "Total discount:", total_discount);
    printf("%-18s %d RUB\n", "Total amount due:", final_amount);
    printf("---------------------\n");
}

void print_receipt(void) {
    int total_cost, total_discount, final_amount;

    if (!calculate_totals(&total_cost, &total_discount, &final_amount)) {
        printf("Receipt is empty. Please add at least one item.\n");
        return;
    }

    printf("\n======================== RECEIPT ========================\n");
    printf("%-22s | %10s | %5s | %12s\n", "Name", "Unit Price", "Qty", "Total");
    printf("---------------------------------------------------------\n");

    for (int i = 0; i < PRODUCT_COUNT; i++) {
        if (counts[i] == 0) {
            continue;
        }
        int item_cost = catalog[i].price * counts[i];
        printf("%-22s | %10d | %5d | %12d\n",
               catalog[i].name, catalog[i].price, counts[i], item_cost);
    }

    printf("---------------------------------------------------------\n");
    printf("%-41s %10d RUB\n", "Total cost:", total_cost);
    printf("%-41s %10d RUB\n", "Total discount:", total_discount);
    printf("%-41s %10d RUB\n", "Total amount due:", final_amount);
    printf("=========================================================\n");
}

int main(void) {
    int choice = 0;
    int position = -1;

    while (choice != 6) {
        printf("\n=== ELECTRONIC CASH REGISTER ===\n");
        printf("1. Scan next item [1001-1015]\n");
        printf("2. Show scanned item description\n");
        printf("3. Add item to receipt\n");
        printf("4. Print receipt\n");
        printf("5. Calculate total amount due\n");
        printf("6. Exit\n");
        printf("Select an option (1-6): ");

        choice = get_menu_choice(1, 6);

        if (choice == MENU_EOF) {
            printf("Input ended. Exiting.\n");
            break;
        }

        if (choice == MENU_ERROR) {
            printf("Error: Please enter a single digit from 1 to 6.\n");
            continue;
        }

        switch (choice) {
            case 1:
                position = scan();
                break;
            case 2:
                print_item(position);
                break;
            case 3:
                add_item(position);
                break;
            case 4:
                print_receipt();
                break;
            case 5:
                print_sum();
                break;
            case 6:
                printf("Session finished. Goodbye!\n");
                break;
        }
    }

    return 0;
}
