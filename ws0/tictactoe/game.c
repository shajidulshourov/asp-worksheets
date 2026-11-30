#include "game.h"

int place_move(char *board, int cell, char player) {
    if (cell < 1 || cell > 9) {
        return 0;
    }
    if (board[cell - 1] != ' ') {
        return 0;
    }
    board[cell - 1] = player;
    return 1;
}

char check_winner(const char *board) {
    int lines[8][3] = {
        {0, 1, 2}, {3, 4, 5}, {6, 7, 8},
        {0, 3, 6}, {1, 4, 7}, {2, 5, 8},
        {0, 4, 8}, {2, 4, 6}
    };
    for (int i = 0; i < 8; i++) {
        char a = board[lines[i][0]];
        char b = board[lines[i][1]];
        char c = board[lines[i][2]];
        if (a != ' ' && a == b && b == c) {
            return a;
        }
    }
    return ' ';
}

int board_full(const char *board) {
    for (int i = 0; i < 9; i++) {
        if (board[i] == ' ') {
            return 0;
        }
    }
    return 1;
}
