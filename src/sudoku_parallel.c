//gcc -O2 -std=c11 -fopenmp sudoku_parallel.c utils.c -o sudoku_parallel

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <omp.h>
#include "utils.h"

volatile int solved_flag=0;
board_t solution;

//standard serial backtracking used inside threads
bool solve_bt(board_t board) {

    if (solved_flag) 
        return true;

    int row,col;

    if (!find_empty(board, &row, &col)) {

        #pragma omp critical
        {
            if (!solved_flag) {
                solved_flag=1;
                copy_board(solution, board);
            }
        }
        return true;

    }

    for (int val=1;val<=9;val++) {

        if (is_valid(board, row, col, val)) {

            board[row][col]=val;
            if (solve_bt(board)) 
                return true;
            board[row][col]=0;

        }

        if (solved_flag) 
            return true;
    }

    return false;

}

//find first empty and return its candidates
int get_candidates(board_t board, int *row_out, int *col_out, int cand[9]) {

    int row,col;
    if (!find_empty(board, &row, &col)) 
        return 0;

    *row_out=row;
    *col_out=col;

    int count=0;
    for (int val=1;val<=9;val++)
        if (is_valid(board, row, col, val))
            cand[count++]=val;

    return count;

}

//1st Parallel Version: OpenMP Tasks
double solve_parallel_tasks(board_t board, int nthreads) {

    solved_flag=0;
    memset(solution, 0, sizeof(solution));

    int row,col,cand[9];
    int no_cand=get_candidates(board, &row, &col, cand);
    double t0=omp_get_wtime();

    #pragma omp parallel num_threads(nthreads)
    {
        #pragma omp single nowait
        {
            
            if (no_cand == 0) {
                solve_bt(board);
            } else {

                for (int i=0;i<no_cand;i++) {
                   
                    int val=cand[i];
                    #pragma omp task firstprivate(val)
                    {
                        board_t local;
                        copy_board(local, board);
                        local[row][col]=val;
                        solve_bt(local);
                    }

                }

            }

        }
    }

    double t1=omp_get_wtime();
    return t1 - t0;

}

//2nd Parallel Version: OpenMP Parallel-For
double solve_parallel_for(board_t board, int nthreads) {

    solved_flag=0;
    memset(solution, 0, sizeof(solution));

    int row,col,cand[9];
    int no_cand=get_candidates(board, &row, &col, cand);
    double t0=omp_get_wtime();

    if (no_cand == 0) {
        solve_bt(board);
    } else {

        #pragma omp parallel num_threads(nthreads)
        {
            #pragma omp for schedule(dynamic)
            for (int i = 0; i < no_cand; i++) {
                if (solved_flag) 
                    continue;

                int val=cand[i];
                board_t local;
                copy_board(local, board);
                local[row][col]=val;

                solve_bt(local);
            }
        }

    }

    double t1=omp_get_wtime();
    return t1-t0;

}

int main(int argc, char **argv) {

    if (argc < 4) {
        printf("Usage: %s puzzle.txt mode threads\n", argv[0]);
        printf("mode 1=tasks\n");
        printf("mode 2=parallel-for\n");
        return 1;
    }

    const char *file=argv[1];
    int mode=atoi(argv[2]);
    int threads=atoi(argv[3]);

    board_t board;

    if (read_board(file, board) != 0) {
        printf("Failed to read the puzzle.\n");
        return 2;
    }

    printf("\nInput Puzzle:\n");
    print_board(board);

    double elapsed=0;

    if (mode == 1)
        elapsed=solve_parallel_tasks(board, threads);
    else
        elapsed=solve_parallel_for(board, threads);

    if (solved_flag) {
        
        printf("\nSolution Found (mode=%d, threads=%d):\n", mode, threads);
        print_board(solution);
        printf("\nVerification: %s.\n", verify_solution(solution) ? "OK" : "FAILED");

    } else {
        printf("No solution found.\n");
    }

    printf("EXECUTION TIME: %f seconds.\n", elapsed);
    return 0;

}