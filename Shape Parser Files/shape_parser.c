#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "shape_parser.h"

#define MAX_NAME_LEN 64 //sets the maximum amount off memory reserved for temporarily storing a shape's name 

/*
LoadShape Library
Opens and parses Shapes_Stroke_Data.txt into a dynamically allocated ShapeLibrary.
*/

int LoadShapeLibrary(const char *filename, ShapeLibrary *lib) /*Here we use "filename" instead of hardcoding "Shape_Stroke_Data.txt" 
                                                                to allow reusability and testing */ 
{
    if (filename == NULL || lib == NULL) // Checking and Rejecting NULL values
        return 0;

    lib->num_shapes = 0;
    lib->shapes = NULL;
    // Opening File
    FILE *fp = fopen(filename, "r"); // opening "filename" in read mode

    if (fp == NULL)
        return 0;

    char keyword[32];
    int total_shapes; // local variable to store the number of shapes in a file and then allocate memory for shapes array

    if (fscanf(fp, "%31s %d", keyword, &total_shapes) != 2 || //File is empty or dosen't have 2 tokens on the first line

        strcmp(keyword, "NumShapes") != 0 || // Keyword is not "NumShapes"

        total_shapes <= 0 || // There are no (or negative; which is not possible) shapes present in the file

        (size_t)total_shapes > SIZE_MAX / sizeof(Shape)) // Checking for integer overflow when allocating memory for shapes
        goto fail;

    lib->shapes = calloc((size_t)total_shapes, sizeof(Shape)); // Allocating a zeroed Shapes array of size total_shapes

    if (lib->shapes == NULL)
        goto fail;

    for (int i = 0; i < total_shapes; i++)
    {
        lib->num_shapes = i + 1;

        char name[MAX_NAME_LEN];
        int num_points;
        // Starting by performing similar failure checks as before, but this time for each shape's name and number of points
        if (fscanf(fp, "%63s %d", name, &num_points) != 2 ||
            num_points <= 0 ||
            (size_t)num_points > SIZE_MAX / sizeof(StrokePoint))
            goto fail;

        lib->shapes[i].name = malloc(strlen(name) + 1);

        if (lib->shapes[i].name == NULL)
            goto fail;

        strcpy(lib->shapes[i].name, name);

        lib->shapes[i].points = malloc((size_t)num_points * sizeof(StrokePoint));

        if (lib->shapes[i].points == NULL)
            goto fail;

        lib->shapes[i].num_points = num_points;

        for (int j = 0; j < num_points; j++) /*For each point in the shape, we read the x, y, and pen values 
                                               from the file and store them in the points array*/ 
        {
            double x, y;
            int pen;

            if (fscanf(fp, "%lf %lf %d", &x, &y, &pen) != 3)
                goto fail;

            if (!isfinite(x) || !isfinite(y) ||
                x < 0.0 || x > 16.0 ||
                y < 0.0 || y > 16.0 ||
                (pen != 0 && pen != 1))
                goto fail;

            lib->shapes[i].points[j].x = x;
            lib->shapes[i].points[j].y = y;
            lib->shapes[i].points[j].pen = pen;
        }
    }

    char extra;

    if (fscanf(fp, " %c", &extra) == 1)
        goto fail;

    fclose(fp);
    return 1;

fail:
    fclose(fp);
    FreeShapeLibrary(lib);
    return 0;
}

/* 
FreeShapeLibrary
Releases all dynamically allocated memory in the library.
*/

void FreeShapeLibrary(ShapeLibrary *lib)
{
    if (lib == NULL)
        return; // Just a guard against NULL 

    for (int i = 0; i < lib->num_shapes; i++)
    {
        free(lib->shapes[i].points); // Freeing the stroke point array for this shape
        free(lib->shapes[i].name); // freeing the name string for this shape
    }

    free(lib->shapes); // Freeing the array itself

    lib->shapes = NULL;
    lib->num_shapes = 0;
}

/*
PrintShapeLibrary
Debug helper: Prints all loaded shapes and their points to the console. 
This function is useful for verifying that the shape library has been loaded correctly.
*/

void PrintShapeLibrary(const ShapeLibrary *lib)
{
    if (lib == NULL)
        return;

    printf("Shape Library: %d shapes\n", lib->num_shapes);

    for (int i = 0; i < lib->num_shapes; i++)
    {
        printf("\n%s: %d points\n",
               lib->shapes[i].name,
               lib->shapes[i].num_points);

        for (int j = 0; j < lib->shapes[i].num_points; j++)
        {
            printf("(%.2f, %.2f, %d)\n",
                   lib->shapes[i].points[j].x,
                   lib->shapes[i].points[j].y,
                   lib->shapes[i].points[j].pen);
        }
    }
}
