/* Игра "Быки и коровы" */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int NumberLength;
int number[5];

void clear_input() {
    while (getchar() != '\n'); // выбросить мусор до конца строки
}

int random(int from, int to) {
    srand(time(NULL) << 16); // + getpid()
    return from + rand() % (to - from + 1);
}

int IsInNumber (int digit) {
    for (int n = 0; n <= NumberLength - 1; n++) {
        if (number[n] == digit)
            return 1;
    }

    return 0;
}

struct GuessRes {
    int cows;
    int oxen;
};

struct GuessRes CheckGuess (int guess[NumberLength]) {
    int cows = 0;
    int oxen = 0;

    for (int n = 0; n <= NumberLength - 1; n++) {
        if (guess[n] == number[n])
            oxen++;
        else if (IsInNumber(guess[n])) {
            cows++;
        } else {
            continue;
        }
    }

    struct GuessRes result = {cows, oxen};
    return result;
}

void GenerateNumber (int length) {
    number[0] = random(1, 9);
    int next_num;

    for (int n = 1; n <= length - 1; n++) {
        do {
            next_num = random(0, 9);                
        } while (IsInNumber(next_num));

        number[n] = next_num;
    }
}

int main(void) {
    do {
        struct GuessRes result;

        printf("Enter a length of a number >>> ");
        scanf("%d", &NumberLength);

        char input[NumberLength];
        int guess[NumberLength];

        printf("Generating the best number for you, wait a second please ;)\n");
        GenerateNumber(NumberLength);

        for (int i = 0; i <= NumberLength - 1; i++)
            printf("%d", number[i]);
        printf("\n");

        printf("Done! Good luck. ");

        do {
            printf("Guess the number >>> ");
            
            scanf("%5s", input);
            for (int i = 0; i < NumberLength; i++)
                guess[i] = input[i] - '0';

            result = CheckGuess(guess);
            printf("Cows: %d; Oxen: %d\n", result.cows, result.oxen);
        } while (result.oxen != NumberLength);

        printf("\nCongratulations! You catched all the oxen.\nENTER to play again. Any other key to exit.\n");
        
        clear_input();
    } while (getchar() == '\n');
}
