/* Breathing Pacer Window - Bonus Project 08
 *
 * A circle that grows while you breathe in, holds, and shrinks
 * while you breathe out. Follow it with your lungs.
 *
 * Same skeleton as Projects 09 and 10. What is new is DRAWING:
 * this program paints its own contents rather than only arranging
 * ready-made controls.
 */

#define UNICODE
#define _UNICODE

#include <windows.h>

#define ID_TICKER 1

/* The 4-7-8 pattern, in tenths of a second. Change these three
 * numbers and the whole exercise changes. */
#define IN_TENTHS    40
#define HOLD_TENTHS  70
#define OUT_TENTHS   80

#define MIN_RADIUS 30
#define MAX_RADIUS 110

static const wchar_t CLASS_NAME[] = L"BreathingPacerWindowClass";

/* Where we are in the cycle, counted in tenths of a second. */
static int elapsed = 0;

/* Plain C. Given a position in the cycle, works out the radius
 * of the circle and which phase we are in. No Windows here at all,
 * which is why it can be tested on its own. */
static int radius_for(int tenths, const wchar_t **phase_out)
{
    int span = MAX_RADIUS - MIN_RADIUS;

    if (tenths < IN_TENTHS) {
        *phase_out = L"Breathe in";
        return MIN_RADIUS + tenths * span / IN_TENTHS;
    }

    if (tenths < IN_TENTHS + HOLD_TENTHS) {
        *phase_out = L"Hold";
        return MAX_RADIUS;
    }

    *phase_out = L"Breathe out";
    {
        int into_out = tenths - IN_TENTHS - HOLD_TENTHS;
        return MAX_RADIUS - into_out * span / OUT_TENTHS;
    }
}

static int cycle_length(void)
{
    return IN_TENTHS + HOLD_TENTHS + OUT_TENTHS;
}

LRESULT CALLBACK WndProc(HWND window, UINT message,
                         WPARAM wParam, LPARAM lParam)
{
    switch (message) {

    case WM_CREATE:
        /* Ten ticks a second gives a smooth circle. */
        SetTimer(window, ID_TICKER, 100, NULL);
        return 0;

    case WM_TIMER:
        elapsed++;

        if (elapsed >= cycle_length()) {
            elapsed = 0;
        }

        /* Do NOT draw here. Ask for a repaint and let WM_PAINT
         * do it - see Step 5 in the chapter. TRUE means erase
         * the background first, which stops the old circle
         * showing through. */
        InvalidateRect(window, NULL, TRUE);
        return 0;

    /* Windows sends this whenever our window needs drawing. */
    case WM_PAINT:
    {
        PAINTSTRUCT paint;
        HDC canvas;
        RECT area;
        const wchar_t *phase = L"";
        int radius;
        int centreX;
        int centreY;
        HBRUSH circleBrush;
        HBRUSH oldBrush;
        HPEN circlePen;
        HPEN oldPen;

        canvas = BeginPaint(window, &paint);
        GetClientRect(window, &area);

        radius = radius_for(elapsed, &phase);
        centreX = area.right / 2;
        centreY = area.bottom / 2 - 10;

        /* A brush fills shapes; a pen draws their outline. */
        circleBrush = CreateSolidBrush(RGB(150, 200, 235));
        circlePen = CreatePen(PS_SOLID, 2, RGB(70, 120, 170));

        /* Selecting swaps ours in and hands back the old one,
         * which must be put back before we destroy ours. */
        oldBrush = (HBRUSH)SelectObject(canvas, circleBrush);
        oldPen = (HPEN)SelectObject(canvas, circlePen);

        Ellipse(canvas,
                centreX - radius, centreY - radius,
                centreX + radius, centreY + radius);

        SelectObject(canvas, oldBrush);
        SelectObject(canvas, oldPen);

        /* Everything created must be deleted, or the program
         * leaks drawing resources every tenth of a second. */
        DeleteObject(circleBrush);
        DeleteObject(circlePen);

        SetBkMode(canvas, TRANSPARENT);
        TextOutW(canvas, centreX - 40, area.bottom - 40,
                 phase, (int)wcslen(phase));

        EndPaint(window, &paint);
        return 0;
    }

    case WM_DESTROY:
        KillTimer(window, ID_TICKER);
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

    window = CreateWindowExW(0, CLASS_NAME, L"Breathing Pacer",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT, 380, 380,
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
