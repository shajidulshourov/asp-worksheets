#ifndef GAME_H
#define GAME_H

int place_move(char *board, int cell, char player);
char check_winner(const char *board);
int board_full(const char *board);

#endif
