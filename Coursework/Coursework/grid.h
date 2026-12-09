#ifndef GRID_H
#define GRID_H
// Function prototypes for grid-related operations
 
int getGridSize(void);
void drawGrid(int gridSize);
float getScaleFactor(int gridSize);
// Function prototypes for serial communication
void sendGCode(char *command);
void drawLine(float x1, float y1,
              float x2, float y2);

#endif