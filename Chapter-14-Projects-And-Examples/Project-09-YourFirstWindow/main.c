/* Your First Window - Project 09
 *
 * A real window, in plain C. One piece of text and one button.
 * Click the button and the text changes.
 *
 * This is the longest "hello" in the book, and every line of it is
 * explained in the chapter. Project 10 reuses this same
 * skeleton, so it is worth meeting properly once.
 */

/* These two lines must come BEFORE windows.h. They ask for the
 * Unicode version of Windows, which is the modern one and the one
 * that can display every language's characters. */
#define UNICODE
#define _UNICODE

#include <windows.h>

/* A number of our own choosing that identifies the button. Windows
 * hands it back to us when the button is clicked, which is how we
 * know WHICH control was pressed. Anything from 1 upwards is fine. */
#define ID_BUTTON 101

/* The name we register our kind of window under. It is only ever
 * used by us, and it never appears on screen. */
static const wchar_t CLASS_NAME[] = L"OneThingWindowClass";

/* Handles to the two child controls, so WndProc can reach them.
 * A HWND is a "handle to a window" - Windows' name for one thing
 * on screen. Buttons and text are windows too. */
static HWND textLabel;
static HWND clickButton;

/* Windows calls THIS function every time something happens to our
 * window. We never call it ourselves. See Step 5 in the chapter. */
LRESULT CALLBACK WndProc(HWND window, UINT message,
                         WPARAM wParam, LPARAM lParam)
{
    /* static means this keeps its value between calls, unlike an
     * ordinary local variable which would reset to 0 every time. */
    static int clicks = 0;

    switch (message) {

    /* Sent once, as the window is being created. This is where
     * child controls go. */
    case WM_CREATE:
        textLabel = CreateWindowExW(
            0,                                  /* no extra style   */
            L"STATIC",                          /* a piece of text  */
            L"What is the ONE thing today?",    /* what it says     */
            WS_CHILD | WS_VISIBLE | SS_CENTER,  /* how it behaves   */
            20, 30, 340, 30,                    /* x, y, w, h       */
            window,                             /* its parent       */
            NULL, NULL, NULL);

        clickButton = CreateWindowExW(
            0,
            L"BUTTON",                          /* a push button    */
            L"That Is The Win",
            WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
            110, 90, 160, 40,
            window,
            (HMENU)ID_BUTTON,                   /* our id for it    */
            NULL, NULL);

        return 0;

    /* Sent when a child control does something. For a button,
     * that means it was clicked. */
    case WM_COMMAND:
        /* wParam packs two numbers into one. LOWORD pulls out the
         * bottom half, which is the control's id. */
        if (LOWORD(wParam) == ID_BUTTON) {
            clicks++;

            if (clicks == 1) {
                SetWindowTextW(textLabel, L"Locked in. Everything else is optional.");
                SetWindowTextW(clickButton, L"Change It");
            } else if (clicks % 2 == 0) {
                SetWindowTextW(textLabel, L"What is the ONE thing today?");
                SetWindowTextW(clickButton, L"That Is The Win");
            } else {
                SetWindowTextW(textLabel, L"Locked in. Everything else is optional.");
                SetWindowTextW(clickButton, L"Change It");
            }
        }
        return 0;

    /* Sent when the window has been closed and is going away.
     * PostQuitMessage is what ends the message loop in wWinMain. */
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }

    /* Every message we do NOT handle must be passed on, or the
     * window will not behave like a window at all. */
    return DefWindowProcW(window, message, wParam, lParam);
}

/* A windowed program starts at wWinMain instead of main. */
int WINAPI wWinMain(HINSTANCE instance, HINSTANCE previous,
                    PWSTR commandLine, int showCommand)
{
    WNDCLASSW windowClass;
    HWND window;
    MSG message;

    /* Windows still passes these, and we do not need them. This
     * macro tells the compiler we know, so it stops warning. */
    UNREFERENCED_PARAMETER(previous);
    UNREFERENCED_PARAMETER(commandLine);

    /* STEP 1: describe our kind of window. */
    ZeroMemory(&windowClass, sizeof windowClass);
    windowClass.lpfnWndProc = WndProc;
    windowClass.hInstance = instance;
    windowClass.lpszClassName = CLASS_NAME;
    windowClass.hCursor = LoadCursorW(NULL, IDC_ARROW);
    windowClass.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);

    /* STEP 2: register it, so Windows knows the name. */
    if (!RegisterClassW(&windowClass)) {
        MessageBoxW(NULL, L"Could not register the window class.",
                    L"Error", MB_OK | MB_ICONERROR);
        return 1;
    }

    /* STEP 3: create one actual window of that kind. */
    window = CreateWindowExW(
        0,
        CLASS_NAME,
        L"Today's One Thing",
        WS_OVERLAPPEDWINDOW,                /* title bar, borders   */
        CW_USEDEFAULT, CW_USEDEFAULT,       /* let Windows place it */
        400, 220,                           /* width, height        */
        NULL, NULL, instance, NULL);

    if (window == NULL) {
        MessageBoxW(NULL, L"Could not create the window.",
                    L"Error", MB_OK | MB_ICONERROR);
        return 1;
    }

    /* STEP 4: put it on screen. */
    ShowWindow(window, showCommand);
    UpdateWindow(window);

    /* STEP 5: the message loop. This is the program, from here
     * until the window closes. See Step 7 in the chapter. */
    while (GetMessageW(&message, NULL, 0, 0) > 0) {
        TranslateMessage(&message);
        DispatchMessageW(&message);
    }

    return 0;
}
