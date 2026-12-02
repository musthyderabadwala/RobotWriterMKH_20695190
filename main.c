#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <windows.h>
#include <math.h>

#include "rs232.h"
#include "serial.h"
#include "Shape Parser Files/shape_parser.h"
#include "Drawing Files/drawing.h"
#include "Game Files/game_logic.h"

#define bdrate 115200               /* 115200 baud */

void SendGCode (const char *command);

int SelectPlayerShape(const ShapeLibrary *lib, int player) // Selection of shapes per player.
{
    if (lib == NULL || lib->num_shapes < 2)
        return -1;                          // Invalid Selection if library is NULL or has less than 2 shapes

    int selection;
while (1)
    { 
    printf("\nPlayer %d - Please select your shape:\n", player);

    for (int i = 0; i < lib->num_shapes; i++)
    {
        printf("%d. %s\n", i + 1, lib->shapes[i].name);
    }

    printf("Enter your selection: ");

    if (scanf("%d", &selection) != 1)       // Checking whether the input is a valid integer
    {
        printf("Invalid input. Please enter a number.\n");      // Givinng the player a chance to re-enter the selection.
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF); // Clear the
        
        continue; // Prompt the user again
    }

    if (selection < 1 || selection > lib->num_shapes)
    {
        printf("Please select a number from 1 to %d\n", lib->num_shapes); // Checkingwhether the selected number is within the available range of shapes.
        continue;
    }

    return selection - 1;
}
}


int main()
{
    char buffer[100];
 
    // If we cannot open the port then give up immediatly
    if ( CanRS232PortBeOpened() == -1 )
    {
        printf ("\nUnable to open the COM port (specified in serial.h) ");
        exit (0);
    }

    // Time to wake up the robot
    printf ("\nAbout to wake up the robot\n");

    // We do this by sending a new-line
    sprintf (buffer, "\n");
    // printf ("Buffer to send: %s", buffer); // For diagnostic purposes only, normally comment out
    PrintBuffer (&buffer[0]);
    Sleep(100);

    // This is a special case - we wait  until we see a dollar ($)
    WaitForDollar();

    printf ("\nThe robot is now ready to draw\n");

    //These commands get the robot into 'ready to draw mode' and need to be sent before any writing commands
    sprintf (buffer, "G1 X0 Y0 F1000\n");
    SendGCode(buffer);
    sprintf (buffer, "M3\n");
    SendGCode(buffer);
    sprintf (buffer, "S0\n");
    SendGCode(buffer);

    // Milestone 1 - Load shape data fro mfile into dynamic memory
    ShapeLibrary lib = {0};
     if (!LoadShapeLibrary("Shapes Data/Shapes_Stroke_Data.txt", &lib)) 
     {
        printf("ERROR: Failed to load shape library from Shapes_Stroke_data.txt\n");
        return 1;
     }

    // I am implementing stages to the program to help keep track of the progress and make it easier to debug and test
   
    // STAGE 1: Player shape selection
    if (lib.num_shapes < 2)
    {
        printf("Error: At least two different shapes are required.\n");
        FreeShapeLibrary(&lib);
        CloseRS232Port();
        return 1;
    }

    int player1_index = SelectPlayerShape(&lib, 1);
    int player2_index;

    // Ensuring that Player 2 selects a different shape.
    do
    {
        player2_index = SelectPlayerShape(&lib, 2);

        if (player2_index == player1_index)
        {
            printf("Player 2 must select a different shape from Player 1.\n");
        }

    } while (player2_index == player1_index);

    // Storing the pointers to the selected shapes.
    const Shape *player1_shape = &lib.shapes[player1_index]; //Storing the pointer to the selected shape
    const Shape *player2_shape = &lib.shapes[player2_index];

    printf("\nPlayer 1 selected: %s\n", player1_shape->name);
    printf("Player 2 selected: %s\n", player2_shape->name);


    // STAGE 2: Grid size selection

    double grid_size;

    while (1)
    { // Here the code folllows a similar structure to the shape selection. Implemented chances for re-entry of the drig_size.
        printf("\nEnter grid size in mm (30-100): "); 

        if (scanf("%lf", &grid_size) != 1)
        {
            printf("Invalid input. Please enter a number.\n");

            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF);

            continue;
        }

        if ( grid_size < 30.0 || 
            grid_size > 100.0)
        {
            printf("Grid size must be between 30 and 100 mm.\n");
            continue;
        }

        break;
    }

    printf("\nGrid size selected: %.3f mm\n", grid_size);


    // STAGE 3: Drawing the game grid

    printf("\nDrawing the Tic-Tac-Toe grid...\n");

    if (!DrawGrid(grid_size))
    {
        printf("Error: Unable to draw the grid.\n");
        SendGCode("S0\n");                          // Making sure the pen is raised before exiting
        FreeShapeLibrary(&lib);
        CloseRS232Port();
        return 1;
    }

    printf("Game grid drawn successfully!\n");

    // STAGE 4: Initialising the game
    GameBoard board;
    InitialiseBoard(&board);

    int current_player = 1; // Ensuring that Player 1 starts the game
    int winner = 0;
    int row, column;

    printf("\nThe game is ready! Let the match begin!\n");

    // STAGE 5: Main game loop

    while (winner == 0 && !IsBoardFull(&board))
{
    DisplayGrid(&board);

    printf("\nPlayer %d's turn.\n", current_player);

    // Getting a valid move
    while (1)
    {
        printf("Enter row and column for your move (1-3): ");

        if (scanf("%d %d", &row, &column) != 2)
        {
            printf("Invalid input. Please enter two numbers.\n");

            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF);

            continue;
        }

        if (MakeMove(&board, row, column, current_player)) // Adding the move to the board if valid
        {
            break;
        }
        {
            break;
        }
    }

    // Drawing the selected player's shape, simple ifelse integration to draw the shapes of the players.
    if (current_player == 1)
    {
        DrawShapeAt(player1_shape, row, column, grid_size);
    }
    else
    {
        DrawShapeAt(player2_shape, row, column, grid_size);
    }

    // Checking whether the move wins the game
    winner = CheckWinner(&board);

    if (winner != 0) // A player has won the game.
    {
        DisplayGrid(&board);
        printf("\nPlayer %d wins!\n", winner);

         int row1, col1, row2, col2;

            if (GetWinningLine(&board, &row1, &col1, &row2, &col2))
            {
                 printf("Drawing the winning line...\n");

                if (!DrawingWinningLine(row1, col1, row2, col2, grid_size))
                {
                     printf("Warning: Unable to draw the winning line.\n");
                }
            }   
        break;
    }

    // Switching players
    current_player = (current_player == 1) ? 2 : 1;
}

// Stage 6: Game conclusion and cleanup

if (winner == 0 && IsBoardFull(&board))
{
    DisplayGrid(&board);
    printf("\nThe game is a draw!\n");
}

SendGCode("S0\n"); // Ensuring the pen is raised before exiting
SendGCode("G0 X0 Y0\n"); // Moving the robot back to the origin before exiting

  //Freeing all dynamically allocated shape memory before exit 
    FreeShapeLibrary(&lib);
    printf ("Shape memory freed cleanly.\n");
    
    // Before we exit the program we need to close the COM port
    CloseRS232Port();
    printf("Com port now closed\n");

    return (0);
}

// Send the data to the robot - note in 'PC' mode you need to hit space twice
// as the dummy 'WaitForReply' has a getch() within the function.
/*void SendGCode (const char *command)
{
    // printf ("Command to send: %s", command); // For diagnostic purposes only, normally comment out
    PrintBuffer (command);
    WaitForReply();
    Sleep(100); // Can omit this when using the writing robot but has minimal effect
    // getch(); // Omit this once basic testing with emulator has taken place
}*/
