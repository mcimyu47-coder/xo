// ============================================================
// render.cpp  -  DRAWING WITH WINDOWS GDI
// Works like the HTML <canvas>: you get a "pen" and "brush" and
// call functions like "draw line", "draw rectangle", "draw text".
// This file never changes the game, it only DRAWS it.
// ============================================================
#include "render.h"
#include "theme.h"
#include <string>

// ---------------------------------------------------------------
// Small helper functions
// ---------------------------------------------------------------

// Is the point (x, y) inside the button?
static bool isInside(const Button& b, int x, int y) {
    return x >= b.x && x < b.x + b.w && y >= b.y && y < b.y + b.h;
}

// Draw text centered inside a rectangle
static void drawText(HDC hdc, const std::string& text,
                     int x, int y, int w, int h,
                     int fontSize, bool bold, COLORREF color)
{
    HFONT font = CreateFontA(-fontSize, 0, 0, 0, bold ? FW_BOLD : FW_NORMAL,
                             FALSE, FALSE, FALSE, DEFAULT_CHARSET,
                             OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                             CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE,
                             "Segoe UI");
    HGDIOBJ oldFont = SelectObject(hdc, font);   // use this font from now on
    SetBkMode(hdc, TRANSPARENT);                 // no background behind letters
    SetTextColor(hdc, color);

    RECT rect = { x, y, x + w, y + h };
    DrawTextA(hdc, text.c_str(), -1, &rect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);

    SelectObject(hdc, oldFont);                  // put the old font back
    DeleteObject(font);                          // free the memory
}

// Draw a straight line with a given thickness
static void drawLine(HDC hdc, int x1, int y1, int x2, int y2,
                     int thickness, COLORREF color)
{
    HPEN pen = CreatePen(PS_SOLID, thickness, color);
    HGDIOBJ oldPen = SelectObject(hdc, pen);
    MoveToEx(hdc, x1, y1, nullptr);              // go to the start (pen up)
    LineTo(hdc, x2, y2);                         // draw to the end
    SelectObject(hdc, oldPen);
    DeleteObject(pen);
}

// Draw a rounded button with a label
static void drawButton(HDC hdc, const Button& b, const char* label, int fontSize) {
    HBRUSH brush = CreateSolidBrush(THEME_BUTTON);        // fill color
    HPEN   pen   = CreatePen(PS_SOLID, 2, THEME_BUTTON_BORDER);  // border
    HGDIOBJ oldBrush = SelectObject(hdc, brush);
    HGDIOBJ oldPen   = SelectObject(hdc, pen);

    RoundRect(hdc, b.x, b.y, b.x + b.w, b.y + b.h, 20, 20);   // 20 = corner roundness

    SelectObject(hdc, oldBrush);
    SelectObject(hdc, oldPen);
    DeleteObject(brush);
    DeleteObject(pen);

    drawText(hdc, label, b.x, b.y, b.w, b.h, fontSize, true, THEME_TEXT);
}

// Pixel position of the CENTER of a board cell (0..8)
static int cellCenterX(int cell) { return BOARD_X + (cell % 3) * CELL + CELL / 2; }
static int cellCenterY(int cell) { return BOARD_Y + (cell / 3) * CELL + CELL / 2; }
// cell % 3 = column (0,1,2),   cell / 3 = row (0,1,2)

// ---------------------------------------------------------------
// MENU SCREEN
// ---------------------------------------------------------------
static void drawMenu(HDC hdc) {
    drawText(hdc, TEXT_MENU_TITLE, 0, 70, WINDOW_W, 50, 38, true, THEME_X);
    drawText(hdc, TEXT_MENU_SUBTITLE, 0, 125, WINDOW_W, 30, 17, false, THEME_SMALL_TEXT);

    for (int i = 0; i < MENU_BUTTON_COUNT; i++) {
        drawButton(hdc, menuButton(i), MENU_LABELS[i], 18);
    }

    drawText(hdc, TEXT_MENU_FOOTER, 0, WINDOW_H - 50, WINDOW_W, 30, 14, false, THEME_SMALL_TEXT);
}

// ---------------------------------------------------------------
// GAME SCREEN
// ---------------------------------------------------------------

// Decide the status text (and its color) shown under the board
static std::string statusText(const Game& game, COLORREF& color) {
    if (game.roundOver) {
        color = THEME_WIN_LINE;
        if (game.winner == ' ')               return "Durang!";
        if (game.mode == MODE_PVP)            return std::string("G'olib: o'yinchi ") + game.winner + "!";
        if (game.winner == 'X')               return "Siz yutdingiz!";
        return "Kompyuter yutdi!";
    }
    color = THEME_TEXT;
    if (game.mode == MODE_PVP)                return std::string("Navbat: o'yinchi ") + game.turn;
    if (game.turn == 'X')                     return "Navbat: Siz (X)";
    return "Kompyuter o'ylamoqda...";
}

static void drawBoard(HDC hdc, const Game& game) {
    // 1) Grid lines: 2 vertical + 2 horizontal
    for (int i = 1; i < 3; i++) {
        int x = BOARD_X + i * CELL;
        int y = BOARD_Y + i * CELL;
        drawLine(hdc, x, BOARD_Y + 4, x, BOARD_Y + 3 * CELL - 4, 6, THEME_GRID);   // vertical
        drawLine(hdc, BOARD_X + 4, y, BOARD_X + 3 * CELL - 4, y, 6, THEME_GRID);   // horizontal
    }

    // 2) The X and O marks
    const int pad = 26;                          // space between the cell edge and the mark
    for (int cell = 0; cell < 9; cell++) {
        if (game.board[cell] == ' ') continue;   // empty cell, nothing to draw

        int left   = BOARD_X + (cell % 3) * CELL + pad;
        int top    = BOARD_Y + (cell / 3) * CELL + pad;
        int right  = left + CELL - 2 * pad;
        int bottom = top  + CELL - 2 * pad;

        if (game.board[cell] == 'X') {
            drawLine(hdc, left, top, right, bottom, 11, THEME_X);      // "\"
            drawLine(hdc, left, bottom, right, top, 11, THEME_X);      // "/"
        } else {
            HPEN pen = CreatePen(PS_SOLID, 11, THEME_O);
            HGDIOBJ oldPen   = SelectObject(hdc, pen);
            HGDIOBJ oldBrush = SelectObject(hdc, GetStockObject(NULL_BRUSH));  // hollow circle
            Ellipse(hdc, left, top, right, bottom);
            SelectObject(hdc, oldPen);
            SelectObject(hdc, oldBrush);
            DeleteObject(pen);
        }
    }

    // 3) The winning line: from the first winning cell to the last one
    if (game.hasWinLine) {
        int x1 = cellCenterX(game.winLine[0]), y1 = cellCenterY(game.winLine[0]);
        int x2 = cellCenterX(game.winLine[2]), y2 = cellCenterY(game.winLine[2]);
        drawLine(hdc, x1, y1, x2, y2, 8, THEME_WIN_LINE);
    }
}

static void drawGameScreen(HDC hdc, const Game& game) {
    // Top: mode name and back button
    drawText(hdc, MODE_NAMES[game.mode], 30, 20, 270, 36, 18, true, THEME_SMALL_TEXT);
    drawButton(hdc, backButton(), TEXT_BACK_BUTTON, 15);

    // Scores
    std::string scores = "X: " + std::to_string(game.scoreX) +
                         "   |   O: " + std::to_string(game.scoreO) +
                         "   |   Durang: " + std::to_string(game.draws);
    drawText(hdc, scores, 30, 70, WINDOW_W - 60, 30, 17, true, THEME_TEXT);

    // Board
    drawBoard(hdc, game);

    // Status and hint under the board
    COLORREF statusColor;
    std::string status = statusText(game, statusColor);
    drawText(hdc, status, 30, 488, WINDOW_W - 60, 32, 19, true, statusColor);

    const char* hint = game.roundOver ? TEXT_HINT_GAMEOVER : TEXT_HINT_PLAYING;
    drawText(hdc, hint, 30, 526, WINDOW_W - 60, 28, 14, false, THEME_SMALL_TEXT);
}

// ---------------------------------------------------------------
// PUBLIC FUNCTIONS (used by main.cpp)
// ---------------------------------------------------------------
void drawEverything(HDC hdc, const Game& game) {
    // Paint the whole window with the background color
    HBRUSH bg = CreateSolidBrush(THEME_BACKGROUND);
    RECT all = { 0, 0, WINDOW_W, WINDOW_H };
    FillRect(hdc, &all, bg);
    DeleteObject(bg);

    if (game.screen == SCREEN_MENU) drawMenu(hdc);
    else                            drawGameScreen(hdc, game);
}

int whatIsAt(const Game& game, int x, int y) {
    if (game.screen == SCREEN_MENU) {
        for (int i = 0; i < MENU_BUTTON_COUNT; i++) {
            if (isInside(menuButton(i), x, y)) return i;       // 0..3
        }
        return HIT_NONE;
    }

    // Game screen
    if (isInside(backButton(), x, y)) return HIT_BACK;

    int boardX = x - BOARD_X;          // position relative to the board's corner
    int boardY = y - BOARD_Y;
    if (boardX >= 0 && boardX < 3 * CELL && boardY >= 0 && boardY < 3 * CELL) {
        int column = boardX / CELL;    // 0, 1 or 2
        int row    = boardY / CELL;    // 0, 1 or 2
        return HIT_CELL_START + row * 3 + column;
    }
    return HIT_NONE;
}
