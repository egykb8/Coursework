#include <stdio.h>
#include <stdlib.h>
#include "shapes.h"
#include "grid.h"
#include "serial.h"
#include "rs232.h"
#include <conio.h>
#include <windows.h>
//#define Serial_Mode

#define bdrate 115200               /* 115200 baud */

void SendCommands (char *buffer );

int main()
{
    char buffer[100];
    // If we cannot open the port then give up immediatly
    if ( CanRS232PortBeOpened() == -1 )
    {
        printf ("\nUnable to open the COM port (specified in serial.h) ");
        exit (0);
    }

    // Time to wake up the robot
    printf ("\nAbout to wake up the robot\n");

    // We do this by sending a new-line
    sprintf (buffer, "\n");
    // printf ("Buffer to send: %s", buffer); // For diagnostic purposes only, normally comment out
    PrintBuffer (&buffer[0]);
    Sleep(100);

    // This is a special case - we wait  until we see a dollar ($)
    WaitForDollar();

    printf ("\nThe robot is now ready to draw\n");
    sprintf(buffer, "F1000\n");
    PrintBuffer(buffer);

    sprintf(buffer, "M3\n");
    PrintBuffer(buffer);

    sprintf(buffer, "S0\n");
    PrintBuffer(buffer);
    // Read shapes from the file
    int numShapes;

    Shape *shapes =
        readShapesFile("ShapeStrokeData.txt", &numShapes);

    if (shapes == NULL)
    {
        return 1;
    }

    printf("Loaded %d shapes\n", numShapes);

    for (int i = 0; i < numShapes; i++)
    {
        printf("%s : %d points\n",
               shapes[i].name,
               shapes[i].numPoints);
    }

    // Player 1 and Player 2 shape selection
    int player1choice;
    int player2choice;
    player1choice = selectShape(shapes, numShapes);

    do
    {
        player2choice = selectShape(shapes, numShapes);
        if (player2choice == player1choice)
        {
            printf("Player 2 cannot choose the same shape as Player 1. Please choose again.\n");
        }
    } while (player2choice == player1choice);
    Shape *player1Shape = &shapes[player1choice];
    Shape *player2Shape = &shapes[player2choice];

printf("Player 1 selected: %s\n", player1Shape->name);
printf("Player 2 selected: %s\n", player2Shape->name); 
    
//grid size 
int gridSize = getGridSize();
drawGrid(gridSize);
// Calculate the scale factor based on the grid size
float scaleFactor = getScaleFactor(gridSize);
// board for checking the winner
int board[3][3] =
{
    {EMPTY, EMPTY, EMPTY},
    {EMPTY, EMPTY, EMPTY},
    {EMPTY, EMPTY, EMPTY}
};

float offsetX;
float offsetY;

int row;
int col; 
int currentPlayer = PLAYER1; // Start with Player 1
int moveCount = 0; // To track the number of moves made and when reaches 9 check winner and if no winner then game drawn
while (1)
{
    if (currentPlayer == PLAYER1)
    {
        printf("Player 1's turn (%s)\n", player1Shape->name);
    }
    else
    {
        printf("Player 2's turn (%s)\n", player2Shape->name);
    }
   selectCell(&row, &col);
    if (!isValidMove(board, row, col))
    {
        continue; // Invalid selection, prompt again
    }
    board[row][col] = currentPlayer; // Mark the cell as occupied
    moveCount++; // Increment the move count
    getCellOffset(row, col,
              gridSize,
              scaleFactor,
              &offsetX,
              &offsetY);
    if (currentPlayer == PLAYER1)
        
    {
        drawShape(player1Shape,
          scaleFactor,
          offsetX,
          offsetY); 
        currentPlayer = PLAYER2; // Switch to Player 2
    }
    else
    {
        drawShape(player2Shape,
          scaleFactor,
          offsetX,
          offsetY); 
        currentPlayer = PLAYER1; // Switch back to Player 1
    }
    int winner = checkWinner(board, gridSize);

    if (winner == PLAYER1)
    {
        printf("\nPlayer 1 wins!\n");
        break;
    }

    if (winner == PLAYER2)
    {
        printf("\nPlayer 2 wins!\n");
        break;
    }
    if (moveCount == 9)
    {
    printf("\nGame drawn!\n");
    break;
    }
}   
// Before we exit the program we need to close the COM port
    CloseRS232Port();
    printf("Com port now closed\n");
return 0; 
}
// as the dummy 'WaitForReply' has a getch() within the function.
void SendCommands (char *buffer )
{
    // printf ("Buffer to send: %s", buffer); // For diagnostic purposes only, normally comment out
    PrintBuffer (&buffer[0]);
    WaitForReply();
    Sleep(100); // Can omit this when using the writing robot but has minimal effect
    // getch(); // Omit this once basic testing with emulator has taken place
}