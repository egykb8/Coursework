#include <stdio.h>
#include "grid.h"
#include "serial.h"

void sendGCode(char *command)
{
    PrintBuffer(command);
    WaitForReply();
}

void drawLine(float x1, float y1,
              float x2, float y2)
{
    char buffer[100];

    sprintf(buffer, "S0\n");
    sendGCode(buffer);

    sprintf(buffer, "G0 X%.2f Y%.2f\n", x1, y1);
    sendGCode(buffer);

    sprintf(buffer, "S1000\n");
    sendGCode(buffer);

    sprintf(buffer, "G1 X%.2f Y%.2f\n", x2, y2);
    sendGCode(buffer);

    sprintf(buffer, "S0\n");
    sendGCode(buffer);
}
// Function to get the grid size from the user
int getGridSize(void)
{
    int gridSize;

    do
    {
        printf("Enter grid size (30-100 mm): ");
        scanf("%d", &gridSize);

        if (gridSize < 30 || gridSize > 100)
        {
            printf("Invalid grid size.\n");
        }

    } while (gridSize < 30 || gridSize > 100);

    return gridSize;
}
// Function to draw the grid based on the specified grid size
    void drawGrid(int gridSize)
{
    // Calculate the size of each cell in the grid
    float cellSize = (float)gridSize / 3.0f;

    float v1 = cellSize;
    float v2 = cellSize * 2;

    float h1 = cellSize;
    float h2 = cellSize * 2;

    drawLine(v1, 0, v1, -(float)gridSize);
    drawLine(v2, 0, v2, -(float)gridSize);

    drawLine(0, -(float)h1, (float)gridSize, -(float)h1);
    drawLine(0, -(float)h2, (float)gridSize, -(float)h2);

    char buffer[100];
    sprintf(buffer, "G0 X0 Y0\n");
    sendGCode(buffer);
}
    
    float getScaleFactor(int gridSize)
    {
        float cellSize;
        float drawableSize;
        float scaleFactor;

        cellSize = (float)gridSize / 3.0f;
        // 2mm border on each side, so drawable size is cellSize - 4
        drawableSize = cellSize - 4.0f;
        // 16mm is the size of the drawable area
        scaleFactor = drawableSize / 16.0f;
         printf("\n=== SCALE INFORMATION ===\n");
        printf("Cell size: %.2f mm\n", cellSize);
        printf("Drawable size: %.2f mm\n", drawableSize);
        printf("Scale factor: %.4f\n", scaleFactor);

        return scaleFactor;
    }
    void getCellOffset(int row,
                   int col,
                   int gridSize,
                   float scaleFactor,
                   float *offsetX,
                   float *offsetY)
{
    float cellSize = (float)gridSize / 3.0f;

    float scaledSize = 16.0f * (float)scaleFactor;

    float centreOffset =
        (cellSize - scaledSize) / 2.0f;
    // X increases to the right, Y increases downwards
    *offsetX =
        ((float)col * cellSize) + centreOffset;

    *offsetY =
       - ((float)row * cellSize) - centreOffset;
}