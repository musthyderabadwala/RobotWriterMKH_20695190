#ifndef GAME_LOGIC_H
#define GAME_LOGIC_H

#define BOARD_SIZE 3 //We do this to add flexibility in the board size. 
                    //Realistically we only need it as 3x3 for tic-tac-toe, 
                    //But this allows us to change it if we want to make a bigger game in the future

typedef struct
{
    int cells[BOARD_SIZE][BOARD_SIZE]; // Creating the board as a 2D arrahy of 3x3.
} GameBoard;


void InitialiseBoard(GameBoard *board);
void DisplayGrid(const GameBoard *board);

int IsValidMove(const GameBoard *board, int grid_x, int grid_y);    // Checks the validity of the player's position.
int MakeMove(GameBoard *board, int grid_x, int grid_y, int player); // Places a player's marker on the board

int CheckWinner(const GameBoard *board);
int IsBoardFull(const GameBoard *board);

int GetWinningLine(const GameBoard *board, // Integrates the winning line drawing function with the game logic to get the coordinates of the winning line.
                   int *row1, int *col1, 
                   int *row2, int *col2);

#endif