/* Focus Timer Window - Project 10
 *
 * The countdown from Project 01, in a window this time.
 *
 * The skeleton here is the same one Project 09 explained line by
 * line - register a class, create a window, run a message loop.
 * What is new is SetTimer, which asks Windows to send us a message
 * every second so the clock can tick without the program sleeping.
 */

#define UNICODE
#define _UNICODE

#include <windows.h>
#include <stdio.h>

#define ID_START   101
#define ID_RESET   102
#define ID_TICKER  1          /* our name for the timer */

#define FOCUS_SECONDS (25 * 60)

static const wchar_t CLASS_NAME[] = L"FocusTimerWindowClass";

static HWND clockLabel;
static HWND statusLabel;
static HWND startButton;
static HWND resetButton;

static int remaining = FOCUS_SECONDS;
static int running = 0;

/* Plain C, no Windows in sight. Turns 1505 into "25:05".
 * Project 01 had exactly this function. */
static void format_clock(int total_seconds, wchar_t *buffer, size_t size)
{
    int minutes = total_seconds / 60;
    int seconds = total_seconds % 60;

    swprintf(buffer, size, L"%02d:%02d", minutes, seconds);
}

/* Puts the current time on screen. Called whenever it changes. */
static void redraw_clock(void)
{
    wchar_t clock[16];

    format_clock(remaining, clock, sizeof clock / sizeof clock[0]);
    SetWindowTextW(clockLabel, clock);
}

LRESULT CALLBACK WndProc(HWND window, UINT message,
                         WPARAM wParam, LPARAM lParam)
{
    switch (message) {

    case WM_CREATE:
        clockLabel = CreateWindowExW(0, L"STATIC", L"25:00",
            WS_CHILD | WS_VISIBLE | SS_CENTER,
            20, 25, 340, 60, window, NULL, NULL, NULL);

        /* A bigger font would need extra code, so the clock is
         * simply centred and given room. Room For Expansion has
         * the two lines that make it large. */

        startButton = CreateWindowExW(0, L"BUTTON", L"Start",
            WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
            60, 105, 120, 36, window, (HMENU)ID_START, NULL, NULL);

        resetButton = CreateWindowExW(0, L"BUTTON", L"Reset",
            WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
            200, 105, 120, 36, window, (HMENU)ID_RESET, NULL, NULL);

        statusLabel = CreateWindowExW(0, L"STATIC", L"Ready when you are.",
            WS_CHILD | WS_VISIBLE | SS_CENTER,
            20, 155, 340, 24, window, NULL, NULL, NULL);

        return 0;

    case WM_COMMAND:
        if (LOWORD(wParam) == ID_START) {
            if (!running) {
                /* Ask Windows to send WM_TIMER every 1000
                 * milliseconds until we say stop. */
                SetTimer(window, ID_TICKER, 1000, NULL);
                running = 1;
                SetWindowTextW(startButton, L"Pause");
                SetWindowTextW(statusLabel, L"Running. One thing only.");
            } else {
                KillTimer(window, ID_TICKER);
                running = 0;
                SetWindowTextW(startButton, L"Resume");
                SetWindowTextW(statusLabel, L"Paused. Nothing is lost.");
            }
        }

        if (LOWORD(wParam) == ID_RESET) {
            if (running) {
                KillTimer(window, ID_TICKER);
                running = 0;
            }

            remaining = FOCUS_SECONDS;
            redraw_clock();
            SetWindowTextW(startButton, L"Start");
            SetWindowTextW(statusLabel, L"Ready when you are.");
        }

        return 0;

    /* Windows sends this once per second because of SetTimer. */
    case WM_TIMER:
        if (remaining > 0) {
            remaining--;
        }

        redraw_clock();

        if (remaining == 0) {
            KillTimer(window, ID_TICKER);
            running = 0;
            SetWindowTextW(startButton, L"Start");
            SetWindowTextW(statusLabel, L"Done. Stand up and move.");
        }

        return 0;

    case WM_DESTROY:
        /* Always stop a timer you started. */
        if (running) {
            KillTimer(window, ID_TICKER);
        }

        PostQuitMessage(0);
        return 0;
    }

    return DefWindowProcW(window, message, wParam, lParam);
}

int WINAPI wWinMain(HINSTANCE instance, HINSTANCE previous,
                    PWSTR commandLine, int showCommand)
{
    WNDCLASSW windowClass;
    HWND window;
    MSG message;

    UNREFERENCED_PARAMETER(previous);
    UNREFERENCED_PARAMETER(commandLine);

    ZeroMemory(&windowClass, sizeof windowClass);
    windowClass.lpfnWndProc = WndProc;
    windowClass.hInstance = instance;
    windowClass.lpszClassName = CLASS_NAME;
    windowClass.hCursor = LoadCursorW(NULL, IDC_ARROW);
    windowClass.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);

    if (!RegisterClassW(&windowClass)) {
        MessageBoxW(NULL, L"Could not register the window class.",
                    L"Error", MB_OK | MB_ICONERROR);
        return 1;
    }

    window = CreateWindowExW(0, CLASS_NAME, L"Focus Timer",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT, 400, 240,
        NULL, NULL, instance, NULL);

    if (window == NULL) {
        MessageBoxW(NULL, L"Could not create the window.",
                    L"Error", MB_OK | MB_ICONERROR);
        return 1;
    }

    ShowWindow(window, showCommand);
    UpdateWindow(window);

    while (GetMessageW(&message, NULL, 0, 0) > 0) {
        TranslateMessage(&message);
        DispatchMessageW(&message);
    }

    return 0;
}
