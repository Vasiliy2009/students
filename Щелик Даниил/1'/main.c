#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int king(int x1, int y1, int x2, int y2) {
    int dx = abs(x2 - x1), dy = abs(y2 - y1);
    return (dx <= 1 && dy <= 1 && (dx + dy) > 0);
}

int rook(int x1, int y1, int x2, int y2) {
    int dx = abs(x2 - x1), dy = abs(y2 - y1);
    return (dx == 0 || dy == 0) && (dx + dy) > 0;
}

int bishop(int x1, int y1, int x2, int y2) {
    int dx = abs(x2 - x1), dy = abs(y2 - y1);
    return dx == dy && dx > 0;
}

int queen(int x1, int y1, int x2, int y2) {
    return rook(x1, y1, x2, y2) || bishop(x1, y1, x2, y2);
}

int knight(int x1, int y1, int x2, int y2) {
    int dx = abs(x2 - x1), dy = abs(y2 - y1);
    return (dx == 1 && dy == 2) || (dx == 2 && dy == 1);
}

int main(void) {
    char c1, c2;
    int y1, y2;

    printf("Enter K1 (e.g. a1) and K2 (e.g. h8): ");
    if (scanf(" %c%d %c%d", &c1, &y1, &c2, &y2) != 4) {
        return 1;
    }

    int x1 = c1 - 'a' + 1;
    int x2 = c2 - 'a' + 1;

    if (x1 < 1 || x1 > 8 || x2 < 1 || x2 > 8 || y1 < 1 || y1 > 8 || y2 < 1 || y2 > 8 || (x1 == x2 && y1 == y2)) {
        printf("Invalid input\n");
        return 1;
    }

    int choice;
    printf("Choose piece: 1-King, 2-Queen, 3-Rook, 4-Bishop, 5-Knight: ");
    if (scanf("%d", &choice) != 1 || choice < 1 || choice > 5) {
        printf("Invalid piece\n");
        return 1;
    }

    int can[5];
    can[0] = king(x1, y1, x2, y2);
    can[1] = queen(x1, y1, x2, y2);
    can[2] = rook(x1, y1, x2, y2);
    can[3] = bishop(x1, y1, x2, y2);
    can[4] = knight(x1, y1, x2, y2);

    const char *names[5] = {"King", "Queen", "Rook", "Bishop", "Knight"};

    if (can[choice - 1]) {
        printf("Yes, %s can move\n", names[choice - 1]);
    } else {
        printf("No, %s cannot move\n", names[choice - 1]);
        printf("Other pieces that can move: ");
        int found = 0;
        for (int i = 0; i < 5; i++) {
            if (i != choice - 1 && can[i]) {
                printf("%s ", names[i]);
                found = 1;
            }
        }
        if (!found) {
            printf("none");
        }
        printf("\n");
    }

    return 0;
}