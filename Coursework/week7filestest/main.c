#include <stdio.h>
#include "shapes.h"
#include "grid.h"
#include "serial.h"
#include "rs232.h"

int main()
{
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
char buffer[100];

sprintf(buffer, "F1000");
PrintBuffer(buffer);

sprintf(buffer, "M3");
PrintBuffer(buffer);

sprintf(buffer, "S0");
PrintBuffer(buffer);
drawGrid(gridSize);

float scaleFactor = getScaleFactor(gridSize);
testShapeScaling(player1Shape, scaleFactor);
testShapeScaling(player2Shape, scaleFactor);
drawShape(player1Shape, scaleFactor, 15, -15);
//drawShape(player2Shape, scaleFactor, 15, -15);
return 0; 
}