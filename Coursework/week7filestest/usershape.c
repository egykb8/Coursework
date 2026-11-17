#include <stdio.h>
#include "shapes.h"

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

    } while(choice < 1 || choice > numShapes);

    return choice - 1;   // return array index
}