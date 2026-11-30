#include <stdio.h>
#include "board.h"
#include "game.h"

int main(void) {
    char board[9];
    char player = 'X';

    board_init(board);

    while (1) {
        board_print(board);
        printf("Player %c, choose a cell (1-9): ", player);

        int cell;
        if (scanf("%d", &cell) != 1) {
            printf("Not a number, quitting.\n");
            return 1;
        }

        if (!place_move(board, cell, player)) {
            printf("Invalid move, try again.\n");
            continue;
        }

        if (check_winner(board) == player) {
            board_print(board);
            printf("Player %c wins!\n", player);
            return 0;
        }

        if (board_full(board)) {
            board_print(board);
            printf("It's a draw.\n");
            return 0;
        }

        player = (player == 'X') ? 'O' : 'X';
    }
}
