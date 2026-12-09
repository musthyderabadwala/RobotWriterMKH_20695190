#include <stdio.h>
#include "game_logic.h"

// Initialising all board cells to empty, to ensure a clean start to the game.
void InitialiseBoard(GameBoard *board)
{
    if (board == NULL)
        return;

    for (int row = 0; row < BOARD_SIZE; row++) // This outer loop moves through the rows
    {
        for (int col = 0; col < BOARD_SIZE; col++) // This inner loop moves through the columns
        {
            board->cells[row][col] = 0;
        }
    }
}


// Displaying the board in the terminal, for ease of position selection for the players.
void DisplayGrid(const GameBoard *board)
{
    if (board == NULL)
        return;

    printf("\n    TIC-TAC-TOE\n\n");


    for (int row = BOARD_SIZE - 1; row >= 0; row--)
    {
        // Top border of each row 
        printf("     +-------+-------+-------+\n");

        
        printf("     |       |       |       |\n");

        
        printf("  %d  |", row + 1);

        for (int col = 0; col < BOARD_SIZE; col++)
        {
            // Reading board using the same row column convention as MakeMove()
            int value = board->cells[row][col];

            if (value == 1)
                printf("  P1   |");   /* Player 1 marker */
            else if (value == 2)
                printf("  P2   |");   /* Player 2 marker */
            else
                printf(" (%d,%d) |",row + 1, col + 1); /* empty: show coords */
        }

        printf("\n");

        /* Empty line below the content line */
        printf("     |       |       |       |\n");
    }

    /* Bottom border */
    printf("     +-------+-------+-------+\n");

    /* Column numbers along the bottom */
    printf("          1       2       3\n\n");
}


// Checking whether a player's selected position is valid.
int IsValidMove(const GameBoard *board, int grid_x, int grid_y)
{
    // a routine NULL check
    if (board == NULL)
        return 0;

    // Checking the validity of coordinates (i.e. 1-3)
    if (grid_x < 1 || grid_x > BOARD_SIZE ||
        grid_y < 1 || grid_y > BOARD_SIZE)
        {
            printf ("Please enter a valid grid value (1,1) to (3,3).\n");
            return 0;
        }
        

    // The selected cell must be empty.
    if (board->cells[grid_x - 1][grid_y - 1] != 0)
       {
            printf ("This cell is occupied, please play an empty cell.\n");
            return 0;
        }

    return 1;
}


// Placing a player's marker on the board.
int MakeMove(GameBoard *board, int grid_x, int grid_y, int player)
{
    // Making sure there are only 2 players.
    if (player != 1 && player != 2)
        return 0;

    // Checking the validity of the selected position.
    if (!IsValidMove(board, grid_x, grid_y))
        return 0;

    // Store the player's marker in the selected cell.
    board->cells[grid_x - 1][grid_y - 1] = player;

    return 1;
}

// Checking for the winner
int CheckWinner(const GameBoard *board)
{
    if (board == NULL) // Santiy check to ensure the board is not NULL
        return 0;
    
    /*
    There are 8 possible winning combinations, and we are checking all of them through loops:
    3 horizontal rows, 3 vertical columns, and 2 diagonals. 
    If any of these combinations have the same non-zero value (either 1 for P1 or 2 for P2), 
    that player is declared the winner.
    */

    // Checking all the horizontal rows for a winner
    for (int row = 0; row < BOARD_SIZE; row++)
    {
        if (board->cells[row][0] != 0 &&                    // Sanity check to ensure 3 empty cells are not considered a win
            board->cells[row][0] == board->cells[row][1] &&
            board->cells[row][1] == board->cells[row][2])
        {
            return board->cells[row][0];
        }
    }

    // Checking all the vertical columns for a winner
    for (int col = 0; col < BOARD_SIZE; col++)
    {
        if (board->cells[0][col] != 0 &&
            board->cells[0][col] == board->cells[1][col] &&
            board->cells[1][col] == board->cells[2][col])
        {
            return board->cells[0][col];
        }
    }

    // Checking diagonals from bottom-left to top-right.
    if (board->cells[0][0] != 0 &&
        board->cells[0][0] == board->cells[1][1] &&
        board->cells[1][1] == board->cells[2][2])
    {
        return board->cells[0][0];
    }

    // Checking diagonals from top-left to bottom-right.
    if (board->cells[0][2] != 0 &&
        board->cells[0][2] == board->cells[1][1] &&
        board->cells[1][1] == board->cells[2][0])
    {
        return board->cells[0][2];
    }

    // No winner yet.
    return 0;
}

// Checking if the board is full (i.e., no empty cells left).

int IsBoardFull(const GameBoard *board)
{
    if (board == NULL) // Routine NULL check to ensure the board is not NULL
        return 0;

    for (int row = 0; row < BOARD_SIZE; row++)
    {
        for (int col = 0; col < BOARD_SIZE; col++)
        {
            if (board->cells[row][col] == 0)
                return 0; // Found an empty cell, so the board is not full.
        }
    }

    return 1; // The board is full, i.e. there are no empty cells left.
}

int GetWinningLine(const GameBoard *board, // Integrates the winning line drawing function with the game logic to get the coordinates of the winning line.
                   int *row1, int *col1, 
                   int *row2, int *col2)
{
    if (board == NULL || row1 == NULL || col1 == NULL || // Quick sanity check to ensure the board and pointers are not NULL
        row2 == NULL || col2 == NULL)
        return 0;

    // Checking horizontal rows
    for (int row = 0; row < 3; row++)
    {
        if (board->cells[row][0] != 0 &&
            board->cells[row][0] == board->cells[row][1] &&
            board->cells[row][1] == board->cells[row][2])
        {
            *row1 = row + 1;
            *col1 = 1;
            *row2 = row + 1;
            *col2 = 3;
            return 1;
        }
    }

    // Checking vertical columns
    for (int col = 0; col < 3; col++)
    {
        if (board->cells[0][col] != 0 &&
            board->cells[0][col] == board->cells[1][col] &&
            board->cells[1][col] == board->cells[2][col])
        {
            *row1 = 3;
            *col1 = col + 1;
            *row2 = 1;
            *col2 = col + 1;
            return 1;
        }
    }

    // Checking diagonal 1:  bottom-left to top-right
    if (board->cells[0][0] != 0 &&
        board->cells[0][0] == board->cells[1][1] &&
        board->cells[1][1] == board->cells[2][2])
    {
        *row1 = 3;
        *col1 = 3;
        *row2 = 1;
        *col2 = 1;
        return 1;
    }

    // Checking diagonal 2: top-left to bottom-right
    if (board->cells[2][0] != 0 &&
        board->cells[2][0] == board->cells[1][1] &&
        board->cells[1][1] == board->cells[0][2])
    {
        *row1 = 3;
        *col1 = 1;
        *row2 = 1;
        *col2 = 3;
        return 1;
    }

    return 0;
}