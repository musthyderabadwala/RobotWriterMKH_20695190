
#include <stdio.h>
#include <string.h>

#include "drawing.h"
#include "../Game Files/game_logic.h"
#include "../Shape Parser Files/shape_parser.h"

#define GRID_SIZE 30.0

static int commands_sent = 0;
static int failures = 0;

/* Mock serial communication: print commands instead of sending them
   to the physical Robot Writer. */

int PrintBuffer(char *buffer)
{
    commands_sent++;
    printf("%s", buffer);
    return 0;
}

int WaitForReply(void)
{
    return 0;
}

/* Find a shape in the dynamically loaded shape library. */

const Shape *FindShape(const ShapeLibrary *lib, const char *name)
{
    int i;

    for (i = 0; i < lib->num_shapes; i++)
    {
        if (strcmp(lib->shapes[i].name, name) == 0)
        {
            return &lib->shapes[i];
        }
    }

    return NULL;
}

/* Draw the symbols in the occupied cells of the board.
   Player 1 uses SQUARE; Player 2 uses INVERTED_TRIANGLE. */

int DrawBoardSymbols(const GameBoard *board,
                     const Shape *square,
                     const Shape *triangle)
{
    int row, col;
    int commands_before = commands_sent;

    for (row = 0; row < 3; row++)
    {
        for (col = 0; col < 3; col++)
        {
            if (board->cells[row][col] == 1)
            {
                printf("\nDrawing SQUARE at row %d, column %d\n",
                       row + 1, col + 1);

                DrawShapeAt(square, row + 1, col + 1, GRID_SIZE);
            }
            else if (board->cells[row][col] == 2)
            {
                printf("\nDrawing INVERTED_TRIANGLE at row %d, column %d\n",
                       row + 1, col + 1);

                DrawShapeAt(triangle, row + 1, col + 1, GRID_SIZE);
            }
        }
    }

    return commands_sent > commands_before;
}

/* Generate a complete winning-board simulation. */

void TestWinningBoard(const char *test_name,
                      GameBoard *board,
                      const Shape *square,
                      const Shape *triangle)
{
    int winner;
    int row1, col1, row2, col2;
    int commands_before;

    printf("\n");
    printf("==================================================\n");
    printf("%s\n", test_name);
    printf("==================================================\n");

    DisplayGrid(board);

    commands_sent = 0;
    commands_before = commands_sent;

    /* Step 1: Draw the 30 mm game grid. */

    printf("\n--- Drawing 30 mm game grid ---\n");

    if (!DrawGrid(GRID_SIZE))
    {
        printf("FAIL: Grid drawing failed.\n");
        failures++;
        return;
    }

    /* Step 2: Draw the actual parsed player symbols. */

    printf("\n--- Drawing player symbols ---\n");

    DrawBoardSymbols(board, square, triangle);

    /* Step 3: Identify the winner. */

    winner = CheckWinner(board);

    if (winner == 0)
    {
        printf("FAIL: No winner detected.\n");
        failures++;
        return;
    }

    printf("\nPlayer %d wins!\n", winner);

    /* Step 4: Retrieve the winning-line coordinates. */

    if (!GetWinningLine(board, &row1, &col1, &row2, &col2))
    {
        printf("FAIL: Winning line could not be identified.\n");
        failures++;
        return;
    }

    printf("Winning line: (%d,%d) to (%d,%d)\n",
           row1, col1, row2, col2);

    /* Step 5: Draw the winning line over the completed board. */

    printf("\n--- Drawing winning line ---\n");

    if (!DrawingWinningLine(row1, col1, row2, col2, GRID_SIZE))
    {
        printf("FAIL: Winning-line drawing failed.\n");
        failures++;
        return;
    }

    if (commands_sent > commands_before)
    {
        printf("\nPASS: Complete board G-code generated successfully.\n");
        printf("Total G-code commands: %d\n", commands_sent);
    }
    else
    {
        printf("FAIL: No G-code commands generated.\n");
        failures++;
    }
}

/* Main test sequence. */

int main(void)
{
    ShapeLibrary lib;
    const Shape *square;
    const Shape *triangle;
    GameBoard board;

    printf("ROBOT WRITER - COMPLETE WINNING BOARD G-CODE TESTS\n");

    /* Load the actual shape data file. */

    printf("\nLoading shape library...\n");

    if (!LoadShapeLibrary("../Shapes Data/Shapes_Stroke_Data.txt", &lib))
    {
        printf("FAIL: Could not load shape library.\n");
        return 1;
    }

    printf("Shape library loaded successfully.\n");

    square = FindShape(&lib, "SQUARE");
    triangle = FindShape(&lib, "INVERTED_TRIANGLE");

    if (square == NULL || triangle == NULL)
    {
        printf("FAIL: Required shapes not found in shape library.\n");
        FreeShapeLibrary(&lib);
        return 1;
    }

    printf("SQUARE and INVERTED_TRIANGLE found successfully.\n");

    /* TEST 1: Horizontal win. */

    InitialiseBoard(&board);

    board.cells[0][0] = 1;
    board.cells[0][1] = 1;
    board.cells[0][2] = 1;

    TestWinningBoard("TEST 1 - HORIZONTAL WIN",
                     &board, square, triangle);

    /* TEST 2: Vertical win. */

    InitialiseBoard(&board);

    board.cells[0][1] = 2;
    board.cells[1][1] = 2;
    board.cells[2][1] = 2;

    TestWinningBoard("TEST 2 - VERTICAL WIN",
                     &board, square, triangle);

    /* TEST 3: First diagonal win. */

    InitialiseBoard(&board);

    board.cells[0][0] = 1;
    board.cells[1][1] = 1;
    board.cells[2][2] = 1;

    TestWinningBoard("TEST 3 - FIRST DIAGONAL WIN",
                     &board, square, triangle);

    /* TEST 4: Second diagonal win. */

    InitialiseBoard(&board);

    board.cells[2][0] = 2;
    board.cells[1][1] = 2;
    board.cells[0][2] = 2;

    TestWinningBoard("TEST 4 - SECOND DIAGONAL WIN",
                     &board, square, triangle);

    /* Release dynamically allocated shape-library memory. */

    FreeShapeLibrary(&lib);

    printf("FINAL TEST SUMMARY\n\n");
   
    printf("Total scenarios: 4\n");
    printf("Failures: %d\n", failures);

    if (failures == 0)
    {
        printf("ALL COMPLETE BOARD TESTS PASSED.\n");
    }
    else
    {
        printf("SOME TESTS FAILED. Review the output above.\n");
    }

    return failures == 0 ? 0 : 1;
}
