#include <stdio.h>
#include "grid.h"
#include "serial.h"
#include "shapes.h"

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
int checkWinner(int board[3][3], int gridSize)
{
    // Check rows and columns
    for (int i = 0; i < 3; i++)
    {
        if (board[i][0] != EMPTY &&
            board[i][0] == board[i][1] &&
            board[i][1] == board[i][2])
        {
            drawWinningLine(i, 0, i, 2, gridSize); // Draw horizontal winning line
            return board[i][0]; // Return the winner (PLAYER1 or PLAYER2)
        }

        if (board[0][i] != EMPTY &&
            board[0][i] == board[1][i] &&
            board[1][i] == board[2][i])
        {
            drawWinningLine(0, i, 2, i, gridSize); // Draw vertical winning line
            return board[0][i]; // Return the winner (PLAYER1 or PLAYER2)
        }
    }

    // Check diagonals
    if (board[0][0] != EMPTY &&
        board[0][0] == board[1][1] &&
        board[1][1] == board[2][2])
    {
        drawWinningLine(0, 0, 2, 2, gridSize); // Draw diagonal winning line
        return board[0][0]; // Return the winner (PLAYER1 or PLAYER2)
    }
    
    if (board[0][2] != EMPTY &&
        board[0][2] == board[1][1] &&
        board[1][1] == board[2][0])
    {
        drawWinningLine(0, 2, 2, 0, gridSize); // Draw anti-diagonal winning line
        return board[0][2]; // Return the winner (PLAYER1 or PLAYER2)
    }
    return 0;
    } // No winner yet
    void drawWinningLine(int startRow, int startCol, int endRow, int endCol, int gridSize)
    {
        // Implementation for drawing the winning line
        float cellSize = (float)gridSize / 3.0f;
        float x1 = ((float)startCol * cellSize) + (cellSize / 2.0f);
        float y1 = -((float)startRow * cellSize) - (cellSize / 2.0f);
        float x2 = ((float)endCol * cellSize) + (cellSize / 2.0f);
        float y2 = -((float)endRow * cellSize) - (cellSize / 2.0f);
        drawLine(x1, y1, x2, y2);
    }
