// ============================================================
// logic.cpp  -  THE RULES OF TIC-TAC-TOE + COMPUTER PLAYER
// ============================================================
#include "logic.h"
#include <cstdlib>      // rand()
#include <vector>
#include <algorithm>    // std::max, std::min

// All 8 ways to win: 3 rows, 3 columns, 2 diagonals
static const int WIN_LINES[8][3] = {
    {0, 1, 2}, {3, 4, 5}, {6, 7, 8},     // rows
    {0, 3, 6}, {1, 4, 7}, {2, 5, 8},     // columns
    {0, 4, 8}, {2, 4, 6}                 // diagonals
};

Board newBoard() {
    Board board;
    board.fill(' ');          // put a space in all 9 cells
    return board;
}

bool isFull(const Board& board) {
    for (char cell : board) {             // like foreach
        if (cell == ' ') return false;    // found an empty cell
    }
    return true;
}

char otherPlayer(char player) {
    if (player == 'X') return 'O';
    return 'X';
}

char getWinner(const Board& board, int winningCells[3]) {
    for (int i = 0; i < 8; i++) {
        int a = WIN_LINES[i][0];
        int b = WIN_LINES[i][1];
        int c = WIN_LINES[i][2];

        // The 3 cells must be non-empty and all equal
        if (board[a] != ' ' && board[a] == board[b] && board[a] == board[c]) {
            if (winningCells != nullptr) {      // caller wants to know which cells
                winningCells[0] = a;
                winningCells[1] = b;
                winningCells[2] = c;
            }
            return board[a];                    // 'X' or 'O'
        }
    }
    return ' ';                                 // nobody has won
}

// ---------------- EASY computer: random move ----------------
int easyMove(const Board& board) {
    std::vector<int> emptyCells;
    for (int i = 0; i < 9; i++) {
        if (board[i] == ' ') emptyCells.push_back(i);
    }
    if (emptyCells.empty()) return -1;          // no move possible
    return emptyCells[rand() % emptyCells.size()];
}

// ---------------- HARD computer: Minimax ----------------
// Idea: imagine every possible future of the game, assuming both
// players play perfectly, and pick the move with the best result.
//
// Score:  +10 = the computer wins,  -10 = the human wins,  0 = draw.
// "depth" is how many moves into the future we are. Subtracting it
// makes quick wins score higher than slow wins.
//
// NOTE: "Board board" has no & - it is a COPY, so we can try moves
// on it freely without damaging the real game board.
static int minimax(Board board, char whoseTurn, char ai, int depth) {
    char winner = getWinner(board);
    if (winner == ai)  return 10 - depth;       // computer won
    if (winner != ' ') return depth - 10;       // human won
    if (isFull(board)) return 0;                // draw

    bool computersTurn = (whoseTurn == ai);
    int best = computersTurn ? -100 : 100;      // computer wants high, human wants low

    for (int i = 0; i < 9; i++) {
        if (board[i] != ' ') continue;          // skip taken cells

        Board next = board;                     // copy the board
        next[i] = whoseTurn;                    // try the move
        int score = minimax(next, otherPlayer(whoseTurn), ai, depth + 1);

        if (computersTurn) best = std::max(best, score);
        else               best = std::min(best, score);
    }
    return best;
}

int hardMove(const Board& board, char ai) {
    int bestScore = -100;
    std::vector<int> bestCells;                 // all cells with the best score

    for (int i = 0; i < 9; i++) {
        if (board[i] != ' ') continue;

        Board next = board;
        next[i] = ai;                           // computer tries cell i
        int score = minimax(next, otherPlayer(ai), ai, 1);

        if (score > bestScore) {                // found a better move
            bestScore = score;
            bestCells.clear();
        }
        if (score == bestScore) bestCells.push_back(i);
    }

    if (bestCells.empty()) return -1;
    return bestCells[rand() % bestCells.size()];   // pick randomly among equals
}
