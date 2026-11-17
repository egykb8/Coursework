#include <stdio.h>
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

    void drawGrid(int gridSize)
    {
    float cellSize = gridSize / 3.0;

    float verticalLine1 = cellSize;
    float verticalLine2 = 2 * cellSize;

    float horiztonalLine1 = cellSize;
    float horiztonalLine2 = 2 * cellSize;

    printf("\n===GRID INFORMATION ===\n");
    printf("Grid size = %d x %d mm\n", gridSize, gridSize);
    printf("Cell size = %.2f mm\n", cellSize);

    printf("Vertical Line 1\n");
    printf(" Start: (%.2f,0)\n", verticalLine1);
    printf(" End: (%.2f, -%.2f)\n", verticalLine1, (float)gridSize);

    printf("Vertical Line 2\n");
    printf(" Start: (%.2f,0)\n", verticalLine2);
    printf(" End: (%.2f, -%.2f)\n", verticalLine2, (float)gridSize);

    printf("Horizontal Line 1\n");
    printf(" Start: (0,-%.2f)\n", horiztonalLine1);
    printf(" End: (%.2f, -%.2f)\n", (float)gridSize, horiztonalLine1);

    printf("Horizontal Line 2\n");
    printf(" Start: (0,-%.2f)\n", horiztonalLine2);
    printf(" End: (%.2f, -%.2f)\n", (float)gridSize, horiztonalLine2);
    }
    float getScaleFactor(int gridSize)
    {
        float cellSize;
        float drawableSize;
        float scaleFactor;

        cellSize = gridSize / 3.0;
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