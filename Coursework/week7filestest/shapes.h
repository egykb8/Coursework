#ifndef SHAPES_H
#define SHAPES_H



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
#endif