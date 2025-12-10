//gcc -O2 -std=c11 -fopenmp sudoku_parallel.c utils.c -o sudoku_parallel

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <omp.h>
#include "utils.h"

volatile int solved_flag=0; //solution without compiler optimizations
board_t solution;

//standard serial backtracking used in parallel inside threads
bool solve_bt(board_t board) {

    //solved_flag is shared amongst threads
    if (solved_flag) 
        return true; //solved (a thread already found it)

    int row,col; //empty cell coord

    if (!find_empty(board, &row, &col)) {
        
        #pragma omp critical
        {   //empty cells exists
            if (!solved_flag) { //evitam suprascrierea
                solved_flag=1; //solution found
                copy_board(solution, board);
            }
        }
        return true; //no more empty cells => solved

    }

    //try vals until a valid val is found
    for (int val=1;val<=9;val++) {

        if (is_valid(board, row, col, val)) {

            //try to put the val inside the empty cell
            board[row][col]=val; //temp=val
            if (solve_bt(board)) //try the next empty cell 
                return true; //solved (we can put the value)
            board[row][col]=0; //resets cell to 0 => next val

        }

        //if another thread found the solution we stop
        if (solved_flag) 
            return true;
    }

    return false; //solution not found

}

//find first empty and return its candidates (vals)
int get_candidates(board_t board, int *row_out, int *col_out, int cand[9]) {

    //find first empty cell
    int row,col;
    if (!find_empty(board, &row, &col)) 
        return 0; //solved (cell wasn't empty)

    //first empty cell coord
    *row_out=row;
    *col_out=col;

    //try every val (1-9) and check if its valid
    int count=0;
    for (int val=1;val<=9;val++)
        if (is_valid(board, row, col, val))
            cand[count++]=val;
            //val is good => its a candidate (counts how many vals could an empty cell have)

    return count; //how many vals could an empty cell have
    //each candidate gets to become a thread

}

//1st Parallel Version: OpenMP Tasks
double solve_parallel_tasks(board_t board, int nthreads) {

    //reset state and solution
    solved_flag=0;
    memset(solution, 0, sizeof(solution));

    //finds out number of candidates
    int row,col,cand[9];
    int no_cand=get_candidates(board, &row, &col, cand);

    double t0=omp_get_wtime();

    #pragma omp parallel num_threads(nthreads) //OpenMP creates threads (not all create tasks, only one)
    {
        #pragma omp single nowait //random thread enters, the rest wait to execute tasks
                                 //not mandatory for threads to wait for the block to end
        {
            
            if (no_cand == 0) {
                //puzzle is complete
                solve_bt(board);
            } else {
                //iterate through candidates
                for (int i=0;i<no_cand;i++) {
            
                    int val=cand[i]; //copy the candidate for a task
                    #pragma omp task firstprivate(val) //create a task for each valid cand
                                                      //each task gets their own copy of val
                    {
                        //each task works on a separate board using the solver
                        board_t local;
                        copy_board(local, board);
                        local[row][col]=val; //put val in empty cell
                        solve_bt(local); //start bt with that val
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

    //reset state and solution
    solved_flag=0;
    memset(solution, 0, sizeof(solution));

    //finds out number of candidates
    int row,col,cand[9];
    int no_cand=get_candidates(board, &row, &col, cand);

    double t0=omp_get_wtime();

    if (no_cand == 0) {
        //puzzle is complete
        solve_bt(board);
    } else {

        #pragma omp parallel num_threads(nthreads) //OpenMP creates threads
        {
            #pragma omp for schedule(dynamic) //distribute cand through threads
            //each cand val is processed by a thread
            //if a thread finishes faster, it moves onto another cand val
            for (int i = 0; i < no_cand; i++) {
                if (solved_flag) 
                    continue; //another thread didn't found a solution yet

                int val=cand[i]; //current cand
                board_t local;
                copy_board(local, board); //each thread makes a copy of the board
                local[row][col]=val; //puts val in empty cell
                solve_bt(local); //starts bt on that branch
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