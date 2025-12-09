#include "utils.h"
#include <stdio.h>
#include <string.h>

bool is_valid(board_t board, int row, int col, int val) {

    for (int i=0;i<N;i++) {

        if (board[row][i] == val) 
            return false;
        if (board[i][col] == val)  
            return false;

    }

    int board_row = (row/3)*3, board_col = (col/3)*3;
    for (int i=0;i<3;i++)
        for (int j=0;j<3;j++)
            if (board[board_row+i][board_col+j] == val) 
                return false;

    return true;

}

bool find_empty(board_t board, int *row, int *col) {

    for (int i=0;i<N;i++)
        for (int j=0;j<N;j++)
            if (board[i][j] == 0) { 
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

int read_board(const char *fname, board_t board) {

    FILE *f=fopen(fname,"row");
    
    if (!f) 
        return -1;

    char line[256];
    int row=0;

    while (row < 9 && fgets(line, sizeof(line), f)) {

        int col=0;

        for (int i=0;line[i] && col<9;i++) {
            
            char ch=line[i];
            if (ch >= '1' && ch <= '9') 
                board[row][col++]=ch-'0';
            else if (ch == '0' || ch == '.' || ch == '_') 
                board[row][col++]=0;

        }

        if (col == 9) 
            row++;

    }

    fclose(f);

    return (row == 9 ? 0 : -1);

}

bool verify_solution(board_t board) {

    bool seen[10];

    for (int row=0;row<9;row++) {

        memset(seen,0,sizeof(seen));
        for (int col=0;col<9;col++) {

            int val=board[row][col];
            if (val < 1 || val > 9 || seen[val]) 
                return false;
            seen[val]=1;

        }

    }

    for (int col=0;col<9;col++) {

        memset(seen,0,sizeof(seen));
        for (int row=0;row<9;row++) {

            int val=board[row][col];
            if (val < 1 || val > 9 || seen[val]) 
                return false;
            seen[val]=1;

        }

    }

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

    return true;

}

void copy_board(board_t dst, board_t src) {

    memcpy(dst, src, sizeof(board_t));

}