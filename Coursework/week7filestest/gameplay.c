#include <stdio.h>
#include "grid.h"
#include "serial.h"
#include "shapes.h"

#define EMPTY 0
#define PLAYER1 1
#define PLAYER2 2
void selectCell(int *row, int *col)
{

    do
    {
        printf("Enter a row (0-2): ");
        scanf("%d", row);

        if (*row < 0 || *row > 2)
        {
            printf("Invalid row. Please enter a value between 0 and 2.\n");
        }

    } while (*row < 0 || *row > 2);
    do
    {
        printf("Enter a column (0-2): ");
        scanf("%d", col);

        if (*col < 0 || *col > 2)
        {
            printf("Invalid column. Please enter a value between 0 and 2.\n");
        }

    } while (*col < 0 || *col > 2);
}
int isValidMove(int board[3][3],
                int row,
                int col)
{
    if (board[row][col] != EMPTY)
    {
        printf("Cell already occupied.\n");
        return 0;
    }

    return 1;
}
