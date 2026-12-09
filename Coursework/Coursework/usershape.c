#include <stdio.h>
#include "shapes.h"
#include "serial.h"
// Function to allow the user to select a shape from the available shapes
int selectShape(Shape *shapes, int numShapes)
{
    int choice;

    printf("\nAvailable Shapes:\n");

    for(int i = 0; i < numShapes; i++)
    {
        printf("%d. %s\n", i + 1, shapes[i].name);
    }

    do
    {
        printf("Choose a shape (1-%d): ", numShapes);
        scanf("%d", &choice);
        // Validate the choice
    } while(choice < 1 || choice > numShapes);

    return choice - 1;   // return array index
}
// Function to test the scaling of a shape's points based on the provided scale factor
void testShapeScaling(Shape *shape, float scaleFactor)
{
     printf("\nShape: %s\n", shape->name);
     for (int i = 0; i < shape->numPoints; i++)
     {
        // Calculate the scaled coordinates
            float scaledX = (float)shape->points[i].x * scaleFactor;
            float scaledY = (float)shape->points[i].y * scaleFactor;
            printf("Original Point: (%d, %d), Scaled Point: (%.2f, %.2f)\n",
                   shape->points[i].x, shape->points[i].y,
                   scaledX, scaledY);
      }
}
// Function to draw a shape on the grid based on its points, scale factor, and offsets
void drawShape(Shape *shape,
                       float scaleFactor,
                       float offsetX,
                       float offsetY)
{
    // Print the shape name and number of points
    char buffer[100];

    printf("First point:\n");
    printf("X=%d Y=%d Pen=%d\n",
           shape->points[0].x,
           shape->points[0].y,
           shape->points[0].pen);

        int currentPen = -1; // Initialize to an invalid pen value
    for(int i = 0; i < shape->numPoints; i++)
    {
        // Calculate the scaled and offset coordinates for each point
        float x =
            offsetX +
            (float)shape->points[i].x * scaleFactor;

        float y =
            offsetY -
            (float)shape->points[i].y * scaleFactor;
        if(shape->points[i].pen != currentPen)
        {
            currentPen = shape->points[i].pen;

            if(currentPen == 0)
                PrintBuffer("S0\n");
            else
                PrintBuffer("S1000\n");
        }
        // Generate the appropriate G-code command based on the pen state
        if(shape->points[i].pen == 0)
        {
            sprintf(buffer, "G0 X%.2f Y%.2f\n", x, y);
        }
        else 
        {
            sprintf(buffer, "G1 X%.2f Y%.2f\n", x, y);
        
        }
        printf("%s\n", buffer);
        PrintBuffer(buffer);
    
    }
}