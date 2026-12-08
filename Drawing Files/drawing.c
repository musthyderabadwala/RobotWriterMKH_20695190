#include <stdio.h>
#include <stddef.h>
#include <math.h>
#include "drawing.h"
#include "../serial.h"
#include <windows.h>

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
    if (local_point->x < 0.0 || local_point->x > 16.0 ||
        local_point->y < 0.0 || local_point->y > 16.0)
        return 0;


    // Calculating cell  dimensions and shape scaling factor
    double cell_size = grid_size / 3.0;
    double scale = (cell_size - 4.0) / 16.0; // 4mm margin on each side

    // Finally calculting robot coordinates


    robot_point->x = (grid_x - 1)*cell_size + 2.0 + (scale* local_point->x); // X coordinates for the robot arm, adjusted

    robot_point->y = -(4-grid_y)*cell_size + 2.0 + (scale* local_point->y); // Y coordinates for the robot arm, adjusted

    return 1;
}



// Drawing the grid
int DrawGrid (double grid_size)
{
    char command [80];

        // Validating grid size 
    if (grid_size < 30.0 ||
        grid_size > 100.0)
    {
        printf("Error: Invalid grid size.\n");
        return 0;
    }

    double cell_size = grid_size / 3.0;

    // Ensuring the pen is raised before drawing starts 
    SendGCode("S0\n");

    // Drawing the two vertical lines 
    for (int i = 1; i <= 2; i++)
    {
        double x = i * cell_size;

        // Moving to hte start of the line
        snprintf(command, sizeof(command),
            "G0 X%.3f Y0.000\n", x);        // Using %.3f to format the coordinates to 3 decimal places
        SendGCode(command);

        //Lowering Pen to start the drawing
        SendGCode("S1000\n");

        // Drawing to the end of the line
        snprintf(command, sizeof(command),
            "G1 X%.3f Y%.3f\n", x, -grid_size);
        SendGCode(command);

        // Raisig the pen back
        SendGCode("S0\n");
    }

    // Drawing the two horizontal lines
    for (int i = 1; i <= 2; i++)
    {
        double y = -i * cell_size;

    
        snprintf(command, sizeof(command),
             "G0 X0.000 Y%.3f\n", y);
        SendGCode(command);

    
        SendGCode("S1000\n");

        
        snprintf(command, sizeof(command),
             "G1 X%.3f Y%.3f\n", grid_size, y);
        SendGCode(command);

        
        SendGCode("S0\n");
    }

    return 1;
}
void SendGCode (const char*command)
{
    char buffer [100];

    if (command == NULL)
    return;

    snprintf (buffer, sizeof(buffer), "%s", command);

    PrintBuffer(buffer);
    WaitForReply();
    Sleep(100); // Allow time for the robot to process the command
}

// Draws a selected shape inside a specified grid cell
void DrawShapeAt(
    const Shape *shape, // Shape to bbe drawn
    int grid_x,         // X coordinate for grid position of the shape
    int grid_y,         // Y coordinate for grid positioning of the shape
    double grid_size
)
{
    // Validate the shape and its data
    if (shape == NULL ||
        shape->points == NULL ||
        shape->num_points <= 0)
    {
        printf("Error: Invalid shape supplied.\n");
        return;
    }

    // Track whether the pen is currently lowered
    int pen_down = 0;

    RobotPoint robot_point;

    // Process every point in the shape
    for (int i = 0; i < shape->num_points; i++)
    {
        const StrokePoint *point = &shape->points[i];

        // Validate and transform the local coordinates
        if (point->pen != 0 && point->pen != 1)
        {
            printf("Error: Invalid pen state in shape data.\n");
            SendGCode("S0\n");
            return;
        }

        if (!TransformShapePoint(
                point,
                grid_y,
                grid_x,
                grid_size,
                &robot_point))
        {
            printf("Error: Shape coordinate transformation failed.\n");
            SendGCode("S0\n");
            return;
        }

        char command[100];

        // First point: always approach with pen raised
        if (i == 0)
        {
            SendGCode("S0\n");
            pen_down = 0;

            snprintf(
                command,
                sizeof(command),
                "G0 X%.3f Y%.3f\n",
                robot_point.x,
                robot_point.y
            );

            SendGCode(command);

            // Lower the pen if the first point starts a stroke
            if (point->pen == 1)
            {
                SendGCode("S1000\n");
                pen_down = 1;
            }

            continue;
        }

        // Pen down: draw towards the next point
        if (point->pen == 1)
        {
            if (!pen_down)
            {
                SendGCode("S1000\n");
                pen_down = 1;
            }

            snprintf(
                command,
                sizeof(command),
                "G1 X%.3f Y%.3f\n",
                robot_point.x,
                robot_point.y
            );

            SendGCode(command);
        }

        // Pen up: move without drawing
        else
        {
            if (pen_down)
            {
                SendGCode("S0\n");
                pen_down = 0;
            }

            snprintf(
                command,
                sizeof(command),
                "G0 X%.3f Y%.3f\n",
                robot_point.x,
                robot_point.y
            );

            SendGCode(command);
        }
    }

    // Always finish with the pen raised
    if (pen_down)
    {
        SendGCode("S0\n");
    }

    printf(
        "Shape %s drawn in cell (%d, %d).\n",
        shape->name,
        grid_x,
        grid_y
    );
}

int DrawingWinningLine(int row1, int col1,
                       int row2, int col2,
                       double grid_size)
{
    // Validating the grid size
    if (!isfinite(grid_size) || grid_size < 30.0 || grid_size > 100.0)
        return 0;

    // Validating the coordinates
    if (row1 < 1 || row1 > 3 || col1 < 1 || col1 > 3 ||
        row2 < 1 || row2 > 3 || col2 < 1 || col2 > 3)
        return 0;

    double cell_size = grid_size / 3.0;

    // Calculate centre coordinates
    double start_x = (col1 - 0.5) * cell_size;
    double start_y = -(3.5 - row1) * cell_size;

    double end_x = (col2 - 0.5) * cell_size;
    double end_y = -(3.5 - row2) * cell_size;

 // Calculating  the direction of the winning line
    double dx = end_x - start_x;
    double dy = end_y - start_y;

    double length = sqrt(dx * dx + dy * dy);

    if (length == 0.0)
        return 0;

    double unit_x = dx / length;
    double unit_y = dy / length;

    // Calculating the distance required to reach the grid boundaries
    double max_component = fmax(fabs(unit_x), fabs(unit_y));
    double extension = (cell_size / 2.0) / max_component;

    // Extending both endpoints to the outer grid boundaries
    start_x -= unit_x * extension;
    start_y -= unit_y * extension;

    end_x += unit_x * extension;
    end_y += unit_y * extension;

    char command[100];

    // Ensuring pen is raised before repositioning
    SendGCode("S0\n");

    // Moving to starting point
    snprintf(command, sizeof(command),
             "G0 X%.3f Y%.3f\n", start_x, start_y);
    SendGCode(command);

    // Lowering pen
    SendGCode("S1000\n");

    // Drawing winning line
    snprintf(command, sizeof(command),
             "G1 X%.3f Y%.3f\n", end_x, end_y);
    SendGCode(command);

    // Raising pen after drawing
    SendGCode("S0\n");

    return 1;
}