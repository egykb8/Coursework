#ifndef SHAPES_H
#define SHAPES_H
// Define constants for the game
#define EMPTY 0
#define PLAYER1 1
#define PLAYER2 2
// Define a structure to represent a point in 2D space with a pen state
typedef struct
{
    int x;
    int y;
    int pen;
} Point;
// Define a structure to represent a shape with a name, number of points, and an array of points
typedef struct
{
    char name[50];
    int numPoints;
    Point *points;
} Shape;
// Function prototypes for shape-related operations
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