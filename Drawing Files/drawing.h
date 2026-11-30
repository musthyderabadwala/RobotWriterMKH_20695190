#ifndef DRAWING_H
#define DRAWING_H

#include "../Shape Parser Files/shape_parser.h"

typedef struct {
    double x; // X coordinate for the Robot arm
    double y; // Y coordinate for the Robot arm
} RobotPoint;

// Converts local shape coordinates into robot coordinates for respective grid position and scaling
int TransformShapePoint(
    const StrokePoint *local_point, // Local points of the shapes for scaling purposes
    int grid_x,                     // X coordinate for grid position of the shape
    int grid_y,                     // Y coordinate for grid positioning of the shape
    double grid_size,               // Size of the grid defined
    RobotPoint *robot_point
);


#endif