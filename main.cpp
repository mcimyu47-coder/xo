// ============================================================
// main.cpp  -  THE WINDOW AND THE EVENTS
//
// A Windows program works like a web page: the system sends your
// window MESSAGES (a click, a key press, a timer tick, "please repaint")
// and you react to each one - just like JavaScript event listeners.
//   WM_LBUTTONDOWN  ~  onclick
//   WM_KEYDOWN      ~  onkeydown
//   WM_TIMER        ~  setTimeout callback
//   WM_PAINT        ~  "draw the page now"
// ============================================================
#include <windows.h>
#include <cstdlib>
#include <ctime>
#include "game.h"
#include "render.h"
#include "theme.h"

static Game game;                          // THE one game object (all the state)

const UINT_PTR AI_TIMER_ID = 1;            // id of our timer
const UINT     AI_DELAY_MS = 450;          // computer "thinks" for 450 ms

// ---------------- small helpers ----------------

// Ask Windows to repaint the window (it will send WM_PAINT)
static void redraw(HWND window) {
    InvalidateRect(window, nullptr, FALSE);
}

// Start a 450 ms timer if it's the computer's turn  (like setTimeout)
static void startComputerTimer(HWND window) {
    if (isComputerTurn(game)) SetTimer(window, AI_TIMER_ID, AI_DELAY_MS, nullptr);
}

// Stop the timer (like clearTimeout)
static void stopComputerTimer(HWND window) {
    KillTimer(window, AI_TIMER_ID);
}

static void goToMenu(HWND window) {
    stopComputerTimer(window);
    game.screen = SCREEN_MENU;
    redraw(window);
}

// ---------------- event handlers ----------------

static void onMouseClick(HWND window, int x, int y) {
    int hit = whatIsAt(game, x, y);            // what did the user click?
    if (hit == HIT_NONE) return;

    if (game.screen == SCREEN_MENU) {
        if      (hit == 0) startGame(game, MODE_PVP);
        else if (hit == 1) startGame(game, MODE_EASY);
        else if (hit == 2) startGame(game, MODE_HARD);
        else { DestroyWindow(window); return; }        // button 3 = Exit
    }
    else if (hit == HIT_BACK) {
        goToMenu(window);
        return;
    }
    else if (hit >= HIT_CELL_START) {
        int cell = hit - HIT_CELL_START;               // 0..8
        if (humanClick(game, cell)) {
            startComputerTimer(window);                // now the computer answers
        }
    }
    redraw(window);
}

static void onKeyPress(HWND window, WPARAM key) {
    if (key == VK_ESCAPE) {
        if (game.screen == SCREEN_MENU) DestroyWindow(window);   // close the program
        else                            goToMenu(window);
        return;
    }

    if (game.screen != SCREEN_GAME) return;    // R and M only work in a game

    if (key == 'R') {                          // R = restart the round
        stopComputerTimer(window);
        resetRound(game);
    }
    else if (key == 'M') {                     // M = next mode
        stopComputerTimer(window);
        switchMode(game);
    }
    else return;

    redraw(window);
}

static void onPaint(HWND window) {
    PAINTSTRUCT ps;
    HDC screen = BeginPaint(window, &ps);

    RECT area;
    GetClientRect(window, &area);

    // Double buffering: draw on a hidden picture first, then copy it to the
    // screen in one go. This prevents flickering.
    HDC     hidden = CreateCompatibleDC(screen);
    HBITMAP bitmap = CreateCompatibleBitmap(screen, area.right, area.bottom);
    HGDIOBJ old    = SelectObject(hidden, bitmap);

    drawEverything(hidden, game);                                  // draw on the hidden picture
    BitBlt(screen, 0, 0, area.right, area.bottom, hidden, 0, 0, SRCCOPY);   // copy to the screen

    SelectObject(hidden, old);
    DeleteObject(bitmap);
    DeleteDC(hidden);
    EndPaint(window, &ps);
}

// ---------------- the message handler ----------------
// Windows calls this function for EVERY event of our window.
// "message" tells us what happened; wParam / lParam carry the details.
static LRESULT CALLBACK WindowProc(HWND window, UINT message, WPARAM wParam, LPARAM lParam) {
    switch (message) {

        case WM_PAINT:                      // time to draw
            onPaint(window);
            return 0;

        case WM_ERASEBKGND:                 // we paint the background ourselves
            return 1;

        case WM_LBUTTONDOWN:                // left mouse click
            // The mouse position is packed into lParam
            onMouseClick(window, LOWORD(lParam), HIWORD(lParam));
            return 0;

        case WM_KEYDOWN:                    // a key was pressed
            onKeyPress(window, wParam);
            return 0;

        case WM_TIMER:                      // our 450 ms timer finished
            if (wParam == AI_TIMER_ID) {
                stopComputerTimer(window);
                computerMove(game);         // the computer plays
                redraw(window);
            }
            return 0;

        case WM_DESTROY:                    // the window was closed
            PostQuitMessage(0);             // tell the program to stop
            return 0;
    }
    return DefWindowProc(window, message, wParam, lParam);   // default behavior
}

// ---------------- program start ----------------
// WinMain is the starting point (like main() in a console program)
int WINAPI WinMain(HINSTANCE instance, HINSTANCE, LPSTR, int showMode) {
    std::srand((unsigned)std::time(nullptr));    // make rand() different on every run

    // 1) Describe our window type and register it with Windows
    WNDCLASSA wc = {};
    wc.lpfnWndProc   = WindowProc;               // "call this function for events"
    wc.hInstance     = instance;
    wc.hCursor       = LoadCursor(nullptr, IDC_ARROW);
    wc.lpszClassName = "KrestikNolikWindow";
    RegisterClassA(&wc);

    // 2) Calculate the window size. WINDOW_W x WINDOW_H is the inside area,
    //    AdjustWindowRect adds the title bar and borders.
    DWORD style = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX;  // not resizable
    RECT size = { 0, 0, WINDOW_W, WINDOW_H };
    AdjustWindowRect(&size, style, FALSE);
    int width  = size.right - size.left;
    int height = size.bottom - size.top;

    // Center the window on the screen
    int left = (GetSystemMetrics(SM_CXSCREEN) - width)  / 2;
    int top  = (GetSystemMetrics(SM_CYSCREEN) - height) / 2;

    // 3) Create and show the window
    HWND window = CreateWindowA(wc.lpszClassName, TEXT_WINDOW_TITLE, style,
                                left, top, width, height,
                                nullptr, nullptr, instance, nullptr);
    ShowWindow(window, showMode);
    UpdateWindow(window);

    // 4) The event loop: wait for an event, pass it to WindowProc, repeat.
    //    It ends when PostQuitMessage is called.
    MSG msg;
    while (GetMessage(&msg, nullptr, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    return (int)msg.wParam;
}
