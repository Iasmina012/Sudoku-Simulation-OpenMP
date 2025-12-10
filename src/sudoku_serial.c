//gcc -O2 -std=c11 sudoku_serial.c utils.c -o sudoku_serial

#include <stdio.h>
#include <time.h>
#include "utils.h"

//backtracking
bool solve_serial(board_t board) {

    int row,col;

    if (!find_empty(board, &row, &col))
        return true; //solved (cell wasn't empty)

    for (int val=1;val<=9;val++) {

        if (is_valid(board, row, col, val)) {
            
            //try to put the val inside the empty cell
            board[row][col]=val; //temp=val
            if (solve_serial(board)) //try the next empty cell 
                return true; //solved (we can put the value)
            board[row][col]=0; //resets cell to 0 => next val

        }

    }

    return false;  //we can't put the value, move onto the next val

}

int main(int argc, char **argv) {

    if (argc < 2) {
        printf("Usage: %s puzzle.txt\n", argv[0]);
        return 1;
    }

    board_t board;

    if (read_board(argv[1], board) != 0) {
        printf("Failed to read the puzzle file.\n");
        return 2;
    }

    printf("\nInput Puzzle:\n");
    print_board(board);

    double start = (double)clock() / CLOCKS_PER_SEC;
    bool ok = solve_serial(board);
    double end = (double)clock() / CLOCKS_PER_SEC;

    if (!ok) {
        printf("No solution found.\n");
        return 3;
    }

    printf("\nSolution Found:\n");
    print_board(board);

    printf("\nVerification: %s.\n", verify_solution(board) ? "OK" : "FAILED");
    printf("EXECUTION TIME: %f seconds.\n", end - start);

    return 0;

}