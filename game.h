// ============================================================
// game.h  -  THE GAME STATE (declarations)
// One "Game" object remembers everything about the current game:
// which screen, which mode, the board, whose turn, the scores...
// ============================================================
#pragma once
#include "logic.h"

enum Mode   { MODE_PVP, MODE_EASY, MODE_HARD };   // 2 players / easy AI / hard AI
enum Screen { SCREEN_MENU, SCREEN_GAME };         // which screen is showing

struct Game {
    Screen screen = SCREEN_MENU;
    Mode   mode   = MODE_PVP;

    Board  board  = newBoard();
    char   turn   = 'X';          // whose turn: 'X' or 'O'
    bool   roundOver = false;     // true when someone won or it's a draw
    char   winner = ' ';          // 'X', 'O' or ' ' (no winner)

    int    scoreX = 0, scoreO = 0, draws = 0;

    bool   hasWinLine = false;    // is there a winning line to draw?
    int    winLine[3] = {0, 0, 0};
};

void startGame(Game& game, Mode mode);   // go to the board, scores = 0
void resetRound(Game& game);             // clear the board, keep the scores
void switchMode(Game& game);             // PvP -> Easy -> Hard -> PvP

bool humanClick(Game& game, int cell);   // a person clicked a cell. true = a move was made
bool isComputerTurn(const Game& game);
void computerMove(Game& game);           // let the computer play
