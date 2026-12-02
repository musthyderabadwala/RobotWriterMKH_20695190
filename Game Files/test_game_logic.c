
#include <stdio.h>
#include "game_logic.h"

int tests_run = 0;
int tests_passed = 0;

void CheckTest(int condition, const char *description)
{
    tests_run++;

    if (condition)
    {
        tests_passed++;
        printf("PASS: %s\n", description);
    }
    else
    {
        printf("FAIL: %s\n", description);
    }
}

int main(void)
{
    GameBoard board;

    printf("\n===== GAME LOGIC TESTS =====\n\n");

    // TEST 1: Board initialisation
    InitialiseBoard(&board);

    CheckTest(board.cells[0][0] == 0, "Board initialises empty");
    CheckTest(board.cells[2][2] == 0, "Last cell also initialises empty");

    // TEST 2: Valid moves
    CheckTest(IsValidMove(&board, 1, 1), "Bottom-left coordinate is valid");
    CheckTest(IsValidMove(&board, 3, 3), "Top-right coordinate is valid");

    // TEST 3: Invalid coordinates
    CheckTest(!IsValidMove(&board, 0, 1), "Rejects coordinate below range");
    CheckTest(!IsValidMove(&board, 4, 1), "Rejects coordinate above range");
    CheckTest(!IsValidMove(&board, 1, 4), "Rejects invalid second coordinate");

    // TEST 4: MakeMove
    CheckTest(MakeMove(&board, 1, 1, 1), "Player 1 can make a valid move");
    CheckTest(board.cells[0][0] == 1, "Player 1 is stored in the correct cell");

    CheckTest(!IsValidMove(&board, 1, 1), "Rejects an occupied cell");
    CheckTest(!MakeMove(&board, 1, 1, 2), "Player 2 cannot overwrite Player 1");

    CheckTest(!MakeMove(&board, 2, 2, 3), "Rejects an invalid player number");

    // TEST 5: Horizontal win
    InitialiseBoard(&board);
    board.cells[0][0] = 1;
    board.cells[0][1] = 1;
    board.cells[0][2] = 1;

    CheckTest(CheckWinner(&board) == 1, "Detects horizontal win");

    // TEST 6: Vertical win
    InitialiseBoard(&board);
    board.cells[0][1] = 2;
    board.cells[1][1] = 2;
    board.cells[2][1] = 2;

    CheckTest(CheckWinner(&board) == 2, "Detects vertical win");

    // TEST 7: Diagonal wins
    InitialiseBoard(&board);
    board.cells[0][0] = 1;
    board.cells[1][1] = 1;
    board.cells[2][2] = 1;

    CheckTest(CheckWinner(&board) == 1, "Detects bottom-left to top-right diagonal");

    InitialiseBoard(&board);
    board.cells[0][2] = 2;
    board.cells[1][1] = 2;
    board.cells[2][0] = 2;

    CheckTest(CheckWinner(&board) == 2, "Detects opposite diagonal");

    // TEST 8: No winner
    InitialiseBoard(&board);

    CheckTest(CheckWinner(&board) == 0, "Reports no winner on an empty board");

    // TEST 9: Board full
    for (int row = 0; row < BOARD_SIZE; row++)
    {
        for (int col = 0; col < BOARD_SIZE; col++)
        {
            board.cells[row][col] = 1;
        }
    }

    CheckTest(IsBoardFull(&board), "Detects a full board");

    InitialiseBoard(&board);
    CheckTest(!IsBoardFull(&board), "Detects an incomplete board");

    // TEST SUMMARY
    printf("\n===== TEST SUMMARY =====\n");
    printf("Tests passed: %d / %d\n", tests_passed, tests_run);

    return (tests_passed == tests_run) ? 0 : 1;
}
