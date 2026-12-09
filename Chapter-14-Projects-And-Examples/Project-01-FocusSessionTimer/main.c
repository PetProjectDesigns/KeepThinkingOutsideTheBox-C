/* Focus Session Timer - Project 01
 *
 * A countdown you can see. Pick a focus length and a break length,
 * confirm, then watch the clock run down on one line.
 */

#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/* There is no sleep function in standard C, so each system gets
 * its own. The compiler defines _WIN32 on Windows automatically. */
#ifdef _WIN32
#include <windows.h>
#define SLEEP_ONE_SECOND Sleep(1000)
#else
#include <unistd.h>
#define SLEEP_ONE_SECOND sleep(1)
#endif

#define MAX_LINE 64
#define BAR_WIDTH 30
#define MIN_MINUTES 1
#define MAX_MINUTES 120

/* Turns 1505 seconds into "25:05". */
static void format_time(int total_seconds, char *buffer, size_t size)
{
    int minutes = total_seconds / 60;
    int seconds = total_seconds % 60;

    snprintf(buffer, size, "%02d:%02d", minutes, seconds);
}

/* What reading a line of input turned out to be. Three different
 * things can go "wrong", and they deserve three different answers. */
#define INPUT_NUMBER 1     /* a usable number                       */
#define INPUT_BLANK  0     /* the user just pressed Enter           */
#define INPUT_EOF   -1     /* the input has run out entirely        */
#define INPUT_JUNK  -2     /* something was typed, but not a number */

static int read_number(int *out)
{
    char line[MAX_LINE];
    char *end;
    long value;

    if (fgets(line, (int)sizeof line, stdin) == NULL) {
        return INPUT_EOF;
    }

    line[strcspn(line, "\r\n")] = '\0';

    if (line[0] == '\0') {
        return INPUT_BLANK;
    }

    /* strtol tells us where it stopped reading, which is how we
     * find out whether the WHOLE line was really a number. */
    value = strtol(line, &end, 10);

    while (*end == ' ' || *end == '\t') {
        end++;
    }

    if (end == line || *end != '\0') {
        return INPUT_JUNK;
    }

    *out = (int)value;
    return INPUT_NUMBER;
}

/* Keeps asking until the answer is a number inside the range.
 * Enter on its own accepts the suggested value; typing nonsense
 * asks again rather than silently choosing for you. */
static int ask_minutes(const char *label, int fallback)
{
    int value = 0;

    for (;;) {
        printf("  %s (%d-%d, Enter for %d): ",
               label, MIN_MINUTES, MAX_MINUTES, fallback);

        switch (read_number(&value)) {
        case INPUT_NUMBER:
            if (value >= MIN_MINUTES && value <= MAX_MINUTES) {
                return value;
            }
            printf("  That is outside %d to %d. Try again.\n",
                   MIN_MINUTES, MAX_MINUTES);
            break;

        case INPUT_BLANK:
            return fallback;

        case INPUT_EOF:
            printf("\n  Using %d.\n", fallback);
            return fallback;

        default:
            printf("  That is not a number. Try again.\n");
            break;
        }
    }
}

/* Draws the progress bar in place, using \r to return to the
 * start of the same line instead of moving down. */
static void draw_progress(const char *label, int left, int total)
{
    char clock[16];
    int done = total - left;
    int filled = total > 0 ? done * BAR_WIDTH / total : 0;
    int i;

    format_time(left, clock, sizeof clock);

    printf("\r  %-6s %s  [", label, clock);

    for (i = 0; i < BAR_WIDTH; i++) {
        printf(i < filled ? "#" : "-");
    }

    printf("]");
    fflush(stdout);
}

static void run_countdown(const char *label, int minutes)
{
    int total = minutes * 60;
    int left;

    for (left = total; left > 0; left--) {
        draw_progress(label, left, total);
        SLEEP_ONE_SECOND;
    }

    draw_progress(label, 0, total);
    printf("\n");
}

/* Waits for Enter, so a window opened by double-clicking does not
 * vanish the instant the countdown ends. */
static void wait_for_enter(void)
{
    printf("  Press Enter to close. ");
    fflush(stdout);
    (void)getchar();
}

int main(void)
{
    int focus;
    int rest;
    char focus_clock[16];
    char rest_clock[16];

    printf("\n  FOCUS SESSION TIMER\n\n");

    focus = ask_minutes("Focus minutes", 25);
    rest = ask_minutes("Break minutes", 5);

    format_time(focus * 60, focus_clock, sizeof focus_clock);
    format_time(rest * 60, rest_clock, sizeof rest_clock);

    printf("\n  Focus %s, then a break of %s.\n", focus_clock, rest_clock);
    printf("  Press Enter to start, or Ctrl+C to stop at any time.\n");
    printf("  > ");

    /* Waiting for Enter. End of input means "not now", which is
     * also how this program can be checked automatically. */
    if (getchar() == EOF) {
        printf("\n  Not started.\n\n");
        return 0;
    }

    printf("\n");
    run_countdown("FOCUS", focus);
    printf("\n  Focus done. Stand up.\n\n");

    run_countdown("BREAK", rest);
    printf("\n  Break over. Go again.\n\n");
    wait_for_enter();

    return 0;
}
