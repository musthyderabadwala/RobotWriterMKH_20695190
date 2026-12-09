#include <stdio.h>
#include <math.h>
#include "drawing.h"


int main(void)
{
    int passed = 0;
    int failed = 0;

    RobotPoint result;

    StrokePoint point = {0.0, 0.0, 0};

    /* For Context on the function variables
    int TransformShapePoint(
    const StrokePoint *local_point, // Local points of the shapes for scaling purposes
    int grid_x,                     // X coordinate for grid position of the shape
    int grid_y,                     // Y coordinate for grid positioning of the shape
    double grid_size,               // Size of the grid defined
    RobotPoint *robot_point
    */
   
    // Test 1: Bottom-left cell 
    if (TransformShapePoint(&point, 1, 1, 90.0, &result) &&
        fabs(result.x - 2.0) < 0.000001 &&
        fabs(result.y - (-88.0)) < 0.000001)
    {
        printf("PASS: Bottom-left cell origin\n");
        passed++;
    }
    else
    {
        printf("FAIL: Bottom-left cell origin\n");
        failed++;
    }

    // Test 2: Top-right cell 
    if (TransformShapePoint(&point, 3, 3, 90.0, &result) &&
        fabs(result.x - 62.0) < 0.000001 &&
        fabs(result.y - (-28.0)) < 0.000001)
    {
        printf("PASS: Top-right cell origin\n");
        passed++;
    }
    else
    {
        printf("FAIL: Top-right cell origin\n");
        failed++;
    }

    // Test 3: Bottom-right cell
if (TransformShapePoint(&point, 3, 1, 90.0, &result) &&
    fabs(result.x - 62.0) < 0.000001 &&
    fabs(result.y - (-88.0)) < 0.000001)
{
    printf("PASS: Bottom-right cell origin\n");
    passed++;
}
else
{
    printf("FAIL: Bottom-right cell origin\n");
    failed++;
}

// Test 4: Top-left cell
if (TransformShapePoint(&point, 1, 3, 90.0, &result) &&
    fabs(result.x - 2.0) < 0.000001 &&
    fabs(result.y - (-28.0)) < 0.000001)
{
    printf("PASS: Top-left cell origin\n");
    passed++;
}
else
{
    printf("FAIL: Top-left cell origin\n");
    failed++;
}

    // Test 5: Invalid grid coordinate 
    if (!TransformShapePoint(&point, 4, 1, 90.0, &result))
    {
        printf("PASS: Invalid grid coordinate rejected\n");
        passed++;
    }
    else
    {
        printf("FAIL: Invalid grid coordinate rejected\n");
        failed++;
    }

    // Test 6: Invalid grid size 
    if (!TransformShapePoint(&point, 1, 1, 20.0, &result))
    {
        printf("PASS: Invalid grid size rejected\n");
        passed++;
    }
    else
    {
        printf("FAIL: Invalid grid size rejected\n");
        failed++;
    }

    printf("\nResults: %d passed, %d failed\n", passed, failed);

    return failed == 0 ? 0 : 1;
}