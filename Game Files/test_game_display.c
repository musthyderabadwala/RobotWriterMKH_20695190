#include <stdio.h>
#include <assert.h>
#include "game_logic.h"

int main(void)
{
     GameBoard board;

    // TEST 1: Displaying an empty grid
   
    printf("TEST 1: Displaying an empty grid\n");


    InitialiseBoard(&board);

    DisplayGrid(&board);

    // Checking that all cells are initially empty
    for (int row = 0; row < BOARD_SIZE; row++)
    {
        for (int col = 0; col < BOARD_SIZE; col++)
        {
            assert(board.cells[row][col] == 0);
        }
    }

    printf("\nTEST 1 PASSED: All cells are empty.\n");


    // TEST 2: Displaying player positions
    
    printf("TEST 2: Displaying player positions\n");
  

    // Player 1 placements
    assert(MakeMove(&board, 1, 1, 1));
    assert(MakeMove(&board, 2, 3, 1));

    // Player 2 placements
    assert(MakeMove(&board, 1, 3, 2));
    assert(MakeMove(&board, 3, 2, 2));

    // Checking that the correct players occupy the correct cells
    assert(board.cells[0][0] == 1);
    assert(board.cells[1][2] == 1);
    assert(board.cells[0][2] == 2);
    assert(board.cells[2][1] == 2);

    DisplayGrid(&board);

    printf("\nTEST 2 PASSED: Player positions are correct.\n");

    return 0;
}