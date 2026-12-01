#include <math.h>
#include "drawing.h"
#include "../serial.h"
#include <windows.h> // For Sleep function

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

    robot_point->y = -(4-grid_x)*cell_size + 2.0 + (scale* local_point->y); // Y coordinates for the robot arm, adjusted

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