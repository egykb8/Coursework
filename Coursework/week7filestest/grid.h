#ifndef GRID_H
#define GRID_H

int getGridSize(void);
void drawGrid(int gridSize);
float getScaleFactor(int gridSize);

void sendGCode(char *command);
void drawLine(float x1, float y1,
              float x2, float y2);

#endif