#include <stdio.h>
#include <stdlib.h>

#define SIZE 9

/* ---------- Function Prototypes ---------- */
void printLine();
void printGrid(int grid[SIZE][SIZE]);
int usedInRow(int grid[SIZE][SIZE], int row, int num);
int usedInCol(int grid[SIZE][SIZE], int col, int num);
int usedInBox(int grid[SIZE][SIZE], int startRow, int startCol, int num);
int isSafe(int grid[SIZE][SIZE], int row, int col, int num);
int findEmptyCell(int grid[SIZE][SIZE], int *row, int *col);
int solveSudoku(int grid[SIZE][SIZE]);
void inputSudoku(int grid[SIZE][SIZE]);
void copyGrid(int src[SIZE][SIZE], int dest[SIZE][SIZE]);

/* ---------- Utility Function to print line ---------- */
void printLine()
{
    printf("-------------------------------------\n");
}

/* ---------- Function to print Sudoku Grid ---------- */
void printGrid(int grid[SIZE][SIZE])
{
    int i, j;
    printLine();
    for(i = 0; i < SIZE; i++)
    {
        for(j = 0; j < SIZE; j++)
        {
            if(j % 3 == 0) printf("| ");
            printf("%d ", grid[i][j]);
        }
        printf("|\n");
        if((i+1) % 3 == 0) printLine();
    }
}

/* ---------- Check Row ---------- */
int usedInRow(int grid[SIZE][SIZE], int row, int num)
{
    int col;
    for(col = 0; col < SIZE; col++)
        if(grid[row][col] == num)
            return 1;
    return 0;
}

/* ---------- Check Column ---------- */
int usedInCol(int grid[SIZE][SIZE], int col, int num)
{
    int row;
    for(row = 0; row < SIZE; row++)
        if(grid[row][col] == num)
            return 1;
    return 0;
}

/* ---------- Check 3x3 Box ---------- */
int usedInBox(int grid[SIZE][SIZE], int startRow, int startCol, int num)
{
    int i, j;
    for(i = 0; i < 3; i++)
        for(j = 0; j < 3; j++)
            if(grid[i + startRow][j + startCol] == num)
                return 1;
    return 0;
}

/* ---------- Check Safe Placement ---------- */
int isSafe(int grid[SIZE][SIZE], int row, int col, int num)
{
    return !usedInRow(grid,row,num) &&
           !usedInCol(grid,col,num) &&
           !usedInBox(grid,row - row%3, col - col%3, num);
}

/* ---------- Find Empty Cell ---------- */
int findEmptyCell(int grid[SIZE][SIZE], int *row, int *col)
{
    for(*row = 0; *row < SIZE; (*row)++)
        for(*col = 0; *col < SIZE; (*col)++)
            if(grid[*row][*col] == 0)
                return 1;
    return 0;
}

/* ---------- Backtracking Solver ---------- */
int solveSudoku(int grid[SIZE][SIZE])
{
    int row, col, num;

    if(!findEmptyCell(grid, &row, &col))
        return 1; // Solved

    for(num = 1; num <= 9; num++)
    {
        if(isSafe(grid,row,col,num))
        {
            grid[row][col] = num;

            if(solveSudoku(grid))
                return 1;

            grid[row][col] = 0; // Backtrack
        }
    }
    return 0;
}

/* ---------- User Input Sudoku ---------- */
void inputSudoku(int grid[SIZE][SIZE])
{
    int i, j;
    printf("\nEnter Sudoku Grid (use 0 for empty cells):\n");
    for(i = 0; i < SIZE; i++)
        for(j = 0; j < SIZE; j++)
            scanf("%d", &grid[i][j]);
}

/* ---------- Copy Grid ---------- */
void copyGrid(int src[SIZE][SIZE], int dest[SIZE][SIZE])
{
    int i,j;
    for(i=0;i<SIZE;i++)
        for(j=0;j<SIZE;j++)
            dest[i][j] = src[i][j];
}

/* ---------- MAIN MENU PROGRAM ---------- */
int main()
{
    int choice;
    int grid[SIZE][SIZE] = {
        {5,3,0,0,7,0,0,0,0},
        {6,0,0,1,9,5,0,0,0},
        {0,9,8,0,0,0,0,6,0},
        {8,0,0,0,6,0,0,0,3},
        {4,0,0,8,0,3,0,0,1},
        {7,0,0,0,2,0,0,0,6},
        {0,6,0,0,0,0,2,8,0},
        {0,0,0,4,1,9,0,0,5},
        {0,0,0,0,8,0,0,7,9}
    };

    int userGrid[SIZE][SIZE];

    while(1)
    {
        printf("\n===== SUDOKU SOLVER MENU =====\n");
        printf("1. Solve Default Sudoku\n");
        printf("2. Enter Your Own Sudoku\n");
        printf("3. Exit\n");
        printf("Enter Choice: ");
        scanf("%d",&choice);

        switch(choice)
        {
            case 1:
                printf("\nDefault Sudoku Puzzle:\n");
                printGrid(grid);
                if(solveSudoku(grid))
                {
                    printf("\nSolved Sudoku:\n");
                    printGrid(grid);
                }
                else printf("No Solution Exists!\n");
                break;

            case 2:
                inputSudoku(userGrid);
                printf("\nEntered Sudoku:\n");
                printGrid(userGrid);
                if(solveSudoku(userGrid))
                {
                    printf("\nSolved Sudoku:\n");
                    printGrid(userGrid);
                }
                else printf("No Solution Exists!\n");
                break;

            case 3:
                exit(0);

            default:
                printf("Invalid Choice!\n");
        }
    }
}