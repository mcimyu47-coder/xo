// ============================================================
// theme.h  -  SETTINGS FILE (like a CSS file)
// Colors, sizes and texts live here. Change a value, rebuild,
// and the look of the game changes.
// ============================================================
#pragma once
#include <windows.h>

// ---------- Window size (in pixels) ----------
const int WINDOW_W = 420;
const int WINDOW_H = 580;

// ---------- Board position and size ----------
const int BOARD_X = 45;     // left edge of the board
const int BOARD_Y = 135;    // top edge of the board
const int CELL    = 110;    // one cell is 110 x 110 pixels (board = 330 x 330)

// ---------- Buttons ----------
// A button is just a rectangle: x, y = top-left corner, w = width, h = height
struct Button { int x, y, w, h; };

const int MENU_BUTTON_COUNT = 4;

// Button number i (0..3) in the menu. Each one is lower than the previous.
inline Button menuButton(int i) {
    return { 60, 190 + i * (54 + 18), 300, 54 };   // x, y, width, height
}

// The small "< Menyu" button at the top right of the game screen
inline Button backButton() {
    return { 310, 22, 85, 34 };
}

// ---------- Colors: RGB(red, green, blue), each 0..255 ----------
const COLORREF THEME_BACKGROUND    = RGB(15, 23, 42);
const COLORREF THEME_BUTTON        = RGB(30, 41, 59);
const COLORREF THEME_BUTTON_BORDER = RGB(71, 85, 105);
const COLORREF THEME_GRID          = RGB(59, 74, 94);
const COLORREF THEME_X             = RGB(56, 189, 248);   // light blue
const COLORREF THEME_O             = RGB(244, 80, 110);   // red-pink
const COLORREF THEME_WIN_LINE      = RGB(251, 191, 36);   // yellow
const COLORREF THEME_TEXT          = RGB(241, 245, 249);
const COLORREF THEME_SMALL_TEXT    = RGB(148, 163, 184);

// ---------- Texts ----------
const char* const TEXT_WINDOW_TITLE = "Krestik-Nolik";
const char* const TEXT_MENU_TITLE   = "KRESTIK - NOLIK";
const char* const TEXT_MENU_SUBTITLE = "Rejimni tanlang";
const char* const TEXT_MENU_FOOTER  = "[ESC] Chiqish";
const char* const TEXT_BACK_BUTTON  = "< Menyu";

// Labels of the 4 menu buttons
const char* const MENU_LABELS[MENU_BUTTON_COUNT] = {
    "2 o'yinchi (PvP)",
    "Kompyuter - Oson",
    "Kompyuter - Qiyin (Minimax)",
    "Chiqish"
};

// Mode names shown at the top of the game screen (same order as enum Mode)
const char* const MODE_NAMES[3] = {
    "Rejim: 2 o'yinchi (PvP)",
    "Rejim: Kompyuter - Oson",
    "Rejim: Kompyuter - Qiyin"
};

const char* const TEXT_HINT_PLAYING  = "[M] Rejim   |   [R] Qayta   |   [ESC] Menyu";
const char* const TEXT_HINT_GAMEOVER = "Yangi raund uchun taxtani bosing";
