// ============================================================
// logic.h  -  THE RULES OF TIC-TAC-TOE (declarations)
// This part knows NOTHING about windows or drawing.
// It only works with the board.
// ============================================================
#pragma once
#include <array>

// The board is 9 cells. Each cell holds ' ' (empty), 'X' or 'O'.
//
//    0 | 1 | 2
//    3 | 4 | 5
//    6 | 7 | 8
//
using Board = std::array<char, 9>;

Board newBoard();                               // a board with 9 empty cells
bool  isFull(const Board& board);               // true if no empty cell is left
char  otherPlayer(char player);                 // 'X' -> 'O', 'O' -> 'X'

// Returns 'X' or 'O' if someone has 3 in a row, otherwise ' '.
// If you pass an int array of size 3, it is filled with the winning cells.
char  getWinner(const Board& board, int winningCells[3] = nullptr);

int   easyMove(const Board& board);             // random empty cell
int   hardMove(const Board& board, char ai);    // best cell (Minimax)
