#include "utils.h"
#include <stdio.h>
#include <string.h>

//verifies if we can put val in a sudoku cell (row, col)
bool is_valid(board_t board, int row, int col, int val) {

    for (int i=0;i<N;i++) {

        //searches for val in row and col
        if (board[row][i] == val) 
            return false;
        if (board[i][col] == val)  
            return false;

    }

    //start of subgrid (3x3) 
    int board_row = (row/3)*3, board_col = (col/3)*3;
    //searches for val in subgrid
    for (int i=0;i<3;i++)
        for (int j=0;j<3;j++)
            if (board[board_row+i][board_col+j] == val) 
                return false;

    //val doesn't exist in a row, col and subgrid
    return true;

}

//finds first empty cell
bool find_empty(board_t board, int *row, int *col) {

    for (int i=0;i<N;i++)
        for (int j=0;j<N;j++)
            if (board[i][j] == 0) { 
                //saves empty cell coord (imp for bt in order to place the number)
                *row=i; 
                *col=j; 
                return true; 
            }
        
    return false;

}

void print_board(board_t board) {

    for (int row=0;row<9;row++) {

        for (int col=0;col<9;col++) {

            if (col==3 || col==6) 
                printf("| ");
            printf("%d ", board[row][col]);

        }

        printf("\n");
        if (row==2 || row==5) 
            printf("---------------------\n");

    }

}

//reads sudoku grid file => sudoku board
int read_board(const char *fname, board_t board) {

    FILE *f=fopen(fname,"r");
    
    if (!f) 
        return -1;
    //file does not exist/can't be opened

    char line[256]; //grid file lines
    int row=0;

    //reads 9 lines from file
    while (row < 9 && fgets(line, sizeof(line), f)) {

        int col=0;

        for (int i=0;line[i] && col<9;i++) {
            
            char ch=line[i]; //current character
            if (ch >= '1' && ch <= '9') //[1,9]
                board[row][col++]=ch-'0'; //char to int
            else if (ch == '0' || ch == '.' || ch == '_') 
                board[row][col++]=0; //empty spaces

        }

        //when all cols from a row are read we move onto the next row
        if (col == 9) 
            row++;

    }

    fclose(f);

    //if file doesn't have exactly 9 rows => error
    return (row == 9 ? 0 : -1);

}

bool verify_solution(board_t board) {

    bool seen[10];

    //verifies rows
    for (int row=0;row<9;row++) {

        //always reset seen=0
        memset(seen,0,sizeof(seen));
        for (int col=0;col<9;col++) {
            
            //current cell val
            int val=board[row][col];
            if (val < 1 || val > 9 || seen[val]) //invalid number or already in row
                return false;
            //number not in row
            seen[val]=1;

        }

    }

    //verifies cols
    for (int col=0;col<9;col++) {

        memset(seen,0,sizeof(seen));
        for (int row=0;row<9;row++) {

            int val=board[row][col];
            if (val < 1 || val > 9 || seen[val]) 
                return false;
            seen[val]=1;

        }

    }

    //verifies subgrids
    for (int board_row=0;board_row<9;board_row+=3) {

        for (int board_col=0;board_col<9;board_col+=3) {

            memset(seen,0,sizeof(seen));
            for (int i=0;i<3;i++) {

                for (int j=0;j<3;j++) {

                    int val=board[board_row+i][board_col+j];
                    if (val < 1 || val > 9 || seen[val]) 
                        return false;
                    seen[val]=1;

                }
            
            }
        }

    }

    //row, col, subgrid are unique (1-9)
    return true;

}

//moves current board onto temporary board (blocks not elements)
void copy_board(board_t dst, board_t src) {

    memcpy(dst, src, sizeof(board_t));

}