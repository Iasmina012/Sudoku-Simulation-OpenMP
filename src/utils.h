#ifndef UTILS_H
#define UTILS_H

#include <stdbool.h>

#define N 9
typedef int board_t[N][N];

bool is_valid(board_t board, int row, int col, int val);
bool find_empty(board_t board, int *out_row, int *out_col);
void print_board(board_t board);
int read_board(const char *fname, board_t board);
bool verify_solution(board_t board);
void copy_board(board_t dst, board_t src);

#endif