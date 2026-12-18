// ============================================================
// game.cpp  -  THE GAME FLOW (uses the rules from logic.cpp)
// ============================================================
#include "game.h"

void resetRound(Game& game) {
    game.board      = newBoard();
    game.turn       = 'X';
    game.winner     = ' ';
    game.roundOver  = false;
    game.hasWinLine = false;
    // scores are NOT reset here
}

void startGame(Game& game, Mode mode) {
    game.screen = SCREEN_GAME;
    game.mode   = mode;
    game.scoreX = 0;
    game.scoreO = 0;
    game.draws  = 0;
    resetRound(game);
}

void switchMode(Game& game) {
    Mode next;
    if      (game.mode == MODE_PVP)  next = MODE_EASY;
    else if (game.mode == MODE_EASY) next = MODE_HARD;
    else                             next = MODE_PVP;
    startGame(game, next);
}

// Place the current player's mark and check what happened.
// (static = only used inside this file)
static void playMove(Game& game, int cell) {
    game.board[cell] = game.turn;

    char winner = getWinner(game.board, game.winLine);

    if (winner != ' ') {                         // someone won
        game.roundOver  = true;
        game.winner     = winner;
        game.hasWinLine = true;
        if (winner == 'X') game.scoreX++;
        else               game.scoreO++;
    }
    else if (isFull(game.board)) {               // board full, no winner = draw
        game.roundOver = true;
        game.draws++;
    }
    else {                                       // game goes on
        game.turn = otherPlayer(game.turn);
    }
}

bool isComputerTurn(const Game& game) {
    return game.screen == SCREEN_GAME   // we are on the board screen
        && !game.roundOver              // the round is still running
        && game.mode != MODE_PVP        // there is a computer in this mode
        && game.turn == 'O';            // the computer always plays 'O'
}

bool humanClick(Game& game, int cell) {
    if (game.roundOver) {               // clicking after the end starts a new round
        resetRound(game);
        return false;
    }
    if (isComputerTurn(game)) return false;     // ignore clicks while the computer thinks
    if (game.board[cell] != ' ') return false;  // cell already taken

    playMove(game, cell);
    return true;
}

void computerMove(Game& game) {
    if (!isComputerTurn(game)) return;

    int cell;
    if (game.mode == MODE_EASY) cell = easyMove(game.board);
    else                        cell = hardMove(game.board, 'O');

    if (cell >= 0) playMove(game, cell);
}
