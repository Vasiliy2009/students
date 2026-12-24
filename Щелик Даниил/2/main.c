#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(void) {
    int choice;
    printf("Select the mode:\n");
    printf("Mode 1 - guess the number\n");
    printf("Mode 2 - make up a number\n");
    if (scanf("%d", &choice) != 1) {
        return 1;
    }

    if (choice == 1) {
        int cnt = 1;
        srand((unsigned)time(NULL));
        int secret = rand() % 1000 + 1;
        int user_guess;

        printf("Enter a number: ");
        if (scanf("%d", &user_guess) != 1) {
            return 1;
        }

        while (user_guess != secret) {
            if (user_guess < secret) {
                printf("Incorrect, the guessed number is greater. Try again: ");
            } else {
                printf("Incorrect, the guessed number is smaller. Try again: ");
            }
            if (scanf("%d", &user_guess) != 1) {
                return 1;
            }
            cnt += 1;
        }

        printf("That's right! This is the number %d\n", secret);
        printf("Number of attempts: %d\n", cnt);
        return 0;
    }
    else if (choice == 2) {
        int low = 1;
        int high = 1000;
        int cnt = 0;
        int guess = 0;
        char answer = ' ';

        printf("Make up a number from 1 to 1000 (and remember it).\n");

        while (low <= high) {
            guess = (low + high) / 2;
            cnt += 1;
            printf("Is it your number %d? Enter (<, >, =): ", guess);
            if (scanf(" %c", &answer) != 1) {
                return 1;
            }

            if (answer == '>') {
                low = guess + 1;
            }
            else if (answer == '<') {
                high = guess - 1;
            }
            else if (answer == '=') {
                break;
            }
            else {
                printf("Please enter <, > or =.\n");
                cnt -= 1;
            }
        }

        printf("I guessed your number!! It is %d\n", guess);
        printf("Number of attempts: %d\n", cnt);
        return 0;
    }

    printf("Invalid mode\n");
    return 1;
}