#include <ctype.h>
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

int compare(int* orig, int* candidate, int len,
    int* cows, int* bulls)
{
    *cows = 0;
    *bulls = 0;

    for (int i = 0; i < len; i++) {
        
        if (orig[i] == candidate[i]) {
            (*bulls)++;
            continue;
        }

        for (int j = 0; j < len; j++) {
            if (orig[i] == candidate[j]) {
                (*cows)++;
                break;
            }            
        }
    }

    return *bulls == len;
}

void generate(int* orig, int len) {
    int used[10] = {0};

    orig[0] = 1 + rand() % 9;
    used[orig[0]] = 1;

    for (int i = 1; i < len; i++) {
        int d;
        do {
            d = rand() % 10;
        } while (used[d]);

        used[d] = 1;
        orig[i] = d;
    }
}

enum input_status {
    INPUT_ERROR = -1,
    INPUT_INVALID = 0,
    INPUT_VALID = 1
};

enum input_status read_digits(int *candidate, int len) {
    int count = 0;
    int valid = 1;
    int ch;

    while ((ch = getchar()) != '\n' && ch != EOF) {
        if (count == 0 && isspace((unsigned char)ch)) {
            continue;
        }

        if (isdigit((unsigned char)ch)) {
            int digit = ch - '0';
            int repeated = 0;

            for (int i = 0; i < count; i++) {
                if (candidate[i] == digit) {
                    repeated = 1;
                    break;
                }
            }

            if (count < len && !repeated) {
                candidate[count++] = digit;
            } else {
                valid = 0;
            }
        } else {
            valid = 0;
        }
    }

    if (ch == EOF && count < len) {
        return INPUT_ERROR;
    }

    return valid && (count == len) ? INPUT_VALID : INPUT_INVALID;
}

int main()
{
    srand((unsigned int)time(NULL)); 

    int len = 0;
    int orig[6] = {0};
    int l[1] = {0};
    enum input_status input_status;

    printf("Input the lenght: ");
    input_status = read_digits(l, 1);
    if(input_status == INPUT_INVALID) {
        printf("Error input!\n");
        return 1;
    }
    if (input_status == INPUT_ERROR) {
        return 1;
    }

    len = l[0];

    if (len < 2 || 5 < len) {
        printf("Error: wrong length\n");
        return 1;
    }

    generate(orig, len);

//    for (int i = 0; i < len; i++)
//        printf("%d", orig[i]);
//    printf("\n");

    for(;;) {
        int candidate[6] = {0};
        int cows = 0;
        int bulls = 0;

        printf("Please guess number (length: %d): ", len);

        input_status = read_digits(candidate, len);
        if (input_status == INPUT_ERROR) {
            return 1;
        }
        if(input_status == INPUT_INVALID) {
            printf("Error input!\n");
            continue;
        }

        if (compare(orig, candidate, len, &cows, &bulls)) {
            printf("You're right!!!\n");
            break;
        }

        printf("cows: %d\nbulls: %d\n\n", cows, bulls);
    }

    return 0;
}