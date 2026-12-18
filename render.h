// ============================================================
// render.h  -  DRAWING (declarations)
// ============================================================
#pragma once
#include <windows.h>
#include "game.h"

// What can the mouse be over? (returned by whatIsAt)
const int HIT_NONE       = -1;    // nothing
// 0..3   = menu buttons (only on the menu screen)
const int HIT_BACK       = 10;    // the "< Menyu" button
const int HIT_CELL_START = 100;   // 100..108 = board cells 0..8

// Draw the whole window (menu or game) onto the surface "hdc"
void drawEverything(HDC hdc, const Game& game);

// Which thing is at pixel (x, y)? Returns one of the numbers above.
int whatIsAt(const Game& game, int x, int y);
