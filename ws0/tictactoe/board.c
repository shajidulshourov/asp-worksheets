#include <stdio.h>
#include "board.h"

void board_init(char *board) {
    for (int i = 0; i < 9; i++) {
        board[i] = ' ';
    }
}

void board_print(const char *board) {
    printf("\n");
    for (int r = 0; r < 3; r++) {
        printf(" %c | %c | %c \n", board[r * 3], board[r * 3 + 1], board[r * 3 + 2]);
        if (r < 2) {
            printf("---+---+---\n");
        }
    }
    printf("\n");
}
