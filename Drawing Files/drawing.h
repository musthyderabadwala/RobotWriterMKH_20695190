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
// G-code communication
void SendGCode (const char*command);


// Drawing the Grid
int DrawGrid (double grid_size);

// location of the shape in the grid and the size of the grid
void DrawShapeAt(
    const Shape *shape, // The shape to be drawn
    int grid_x,         // X coordinate for grid position of the shape
    int grid_y,         // Y coordinate for grid positioning of the shape
    double grid_size    // Size of the grid defined
);


// This function draws a line through the winning cells on the grid.
int DrawingWinningLine(
    int grid_x1, int grid_y1, // Starting cell coordinates of the winning line
    int grid_x2, int grid_y2, // Ending cell coordinates of the winning line
    double grid_size
);

#endif