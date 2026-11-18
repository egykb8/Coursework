#ifndef SHAPES_H
#define SHAPES_H

#define EMPTY 0
#define PLAYER1 1
#define PLAYER2 2

typedef struct
{
    int x;
    int y;
    int pen;
} Point;

typedef struct
{
    char name[50];
    int numPoints;
    Point *points;
} Shape;

Shape* readShapesFile(char *filename, int *numShapes);
int selectShape(Shape *shapes, int numShapes);
int getGridSize(void);
void testShapeScaling(Shape *shape, float scaleFactor);
void drawShape(Shape *shape,
               float scaleFactor,
               float offsetX,
               float offsetY);
void getCellOffset(int row,
                   int col,
                   int gridSize,
                   float scaleFactor,
                   float *offsetX,
                   float *offsetY);
void selectCell(int *row, int *col);
int isValidMove(int board[3][3], int row, int col);
int checkWinner(int board[3][3], int gridSize);
void drawWinningLine(int startRow, int startCol, int endRow, int endCol, int gridSize);
#endif