#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "shapes.h"


Shape* readShapesFile(char *filename, int *numShapes)
{
    FILE *fp = fopen(filename, "r");

    if (fp == NULL)
    {
        printf("Error opening file %s\n", filename);
        return NULL;
    }

    // Read number of shapes
    if (fscanf(fp, "NumShapes %d", numShapes) != 1)
    {
        printf("Error reading number of shapes\n");
        fclose(fp);
        return NULL;
    }

    // Allocate memory for shape array
    Shape *shapes = malloc((size_t)*numShapes * sizeof(Shape));

    if (shapes == NULL)
    {
        printf("Memory allocation failed\n");
        fclose(fp);
        return NULL;
    }

    // Read each shape
    for (int i = 0; i < *numShapes; i++)
    {
        if (fscanf(fp, "%s %d",
                   shapes[i].name,
                   &shapes[i].numPoints) != 2)
        {
            printf("Error reading shape data\n");

            for (int k = 0; k < i; k++)
            {
                free(shapes[k].points);
            }

            free(shapes);
            fclose(fp);
            return NULL;
        }

        // Allocate memory for points
        shapes[i].points =
            malloc((size_t)shapes[i].numPoints * sizeof(Point));

        if (shapes[i].points == NULL)
        {
            printf("Memory allocation failed\n");

            for (int k = 0; k < i; k++)
            {
                free(shapes[k].points);
            }

            free(shapes);
            fclose(fp);
            return NULL;
        }

        // Read all points
        for (int j = 0; j < shapes[i].numPoints; j++)
        {
            if (fscanf(fp, "%d %d %d",
                       &shapes[i].points[j].x,
                       &shapes[i].points[j].y,
                       &shapes[i].points[j].pen) != 3)
            {
                printf("Error reading point data\n");

                for (int k = 0; k <= i; k++)
                {
                    free(shapes[k].points);
                }

                free(shapes);
                fclose(fp);
                return NULL;
            }
        }
    }

    fclose(fp);
    return shapes;
}