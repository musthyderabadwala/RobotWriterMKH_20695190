#include <math.h>
#include "drawing.h"

int TransformShapePoint(
    const StrokePoint *local_point, // Local points of the shapes for scaling purposes
    int grid_x,                     // X coordinate for grid position of the shape
    int grid_y,                     // Y coordinate for grid positioning of the shape
    double grid_size,               // Size of the grid defined
    RobotPoint *robot_point
)
{
    // Checking pointers
    if (local_point == NULL || robot_point == NULL)
    return 0; 

    // Validating grid coordinates
    if (grid_x < 1 || grid_x >3 ||
        grid_y < 1 || grid_y > 3)
        return 0;

    // Validating grid size
    if (!isfinite(grid_size) ||
        grid_size < 30.0 || grid_size > 100.0)
        return 0;

    // Validating local shape coordinates
    if (!isfinite(local_point->x) ||        // Checking if the local point coordinates are valid
        !isfinite(local_point->y) ||
        local_point->x < 0.0 || local_point->x > 16.0 ||
        local_point->y < 0.0 || local_point->y > 16.0)
        return 0;


    // Calculating cell  dimensions and shape scaling factor
    double cell_size = grid_size / 3.0;
    double scale = (cell_size - 4.0) / 16.0; // 4mm margin on each side

    // Finally calculting robot coordinates


    robot_point->x = (grid_x - 1)*cell_size + 2.0 + (scale* local_point->x); // X coordinates for the robot arm, adjusted

    robot_point->y = -(4-grid_x)*cell_size + 2.0 + (scale* local_point->y); // Y coordinates for the robot arm, adjusted

    return 1;
}
