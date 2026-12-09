/* Habit Streak Grid - Project 04
 *
 * Four habits, seven days, twenty-eight squares. Fill one in
 * when you do the thing. That is the whole system.
 */

#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define HABITS 4
#define DAYS 7
#define MAX_LINE 40
#define NAME_WIDTH 12

/* A grid, not a row: done[habit][day]. */
static int done[HABITS][DAYS];

static const char *habit_names[HABITS] = {
    "Water", "Move", "Meds", "Sleep by 11"
};

static const char *day_names[DAYS] = {
    "Mon", "Tue", "Wed", "Thu", "Fri", "Sat", "Sun"
};

static void trim_newline(char *text)
{
    text[strcspn(text, "\r\n")] = '\0';
}

static void show_grid(void)
{
    int h;
    int d;

    printf("\n  %*s", NAME_WIDTH, "");

    for (d = 0; d < DAYS; d++) {
        printf(" %4s", day_names[d]);
    }
    printf("\n");

    for (h = 0; h < HABITS; h++) {
        printf("  %-*s", NAME_WIDTH, habit_names[h]);

        for (d = 0; d < DAYS; d++) {
            printf("  [%c]", done[h][d] ? 'X' : ' ');
        }

        printf("   %d\n", h + 1);
    }

    printf("\n");
}

static int total_filled(void)
{
    int h;
    int d;
    int total = 0;

    for (h = 0; h < HABITS; h++) {
        for (d = 0; d < DAYS; d++) {
            if (done[h][d]) {
                total++;
            }
        }
    }

    return total;
}

/* A "complete day" is a whole column: every habit done that day. */
static int day_is_complete(int d)
{
    int h;

    for (h = 0; h < HABITS; h++) {
        if (!done[h][d]) {
            return 0;
        }
    }

    return 1;
}

/* The longest unbroken run of complete days. Walks the columns,
 * counting while the run holds and resetting when it breaks. */
static int longest_streak(void)
{
    int d;
    int run = 0;
    int best = 0;

    for (d = 0; d < DAYS; d++) {
        if (day_is_complete(d)) {
            run++;

            if (run > best) {
                best = run;
            }
        } else {
            run = 0;
        }
    }

    return best;
}

static void show_summary(void)
{
    printf("  %d of %d squares filled  -  best full-day run: %d\n\n",
           total_filled(), HABITS * DAYS, longest_streak());
}

/* Reads "2 5" as habit 2, day 5. Returns 1 when both were valid. */
static int parse_square(const char *line, int *habit, int *day)
{
    char *end;
    long h;
    long d;

    h = strtol(line, &end, 10);

    if (end == line) {
        return 0;
    }

    d = strtol(end, &end, 10);

    while (*end == ' ' || *end == '\t') {
        end++;
    }

    if (*end != '\0') {
        return 0;
    }

    if (h < 1 || h > HABITS || d < 1 || d > DAYS) {
        return 0;
    }

    *habit = (int)h - 1;
    *day = (int)d - 1;
    return 1;
}

static void toggle(const char *line)
{
    int h;
    int d;

    if (!parse_square(line, &h, &d)) {
        printf("  Type a habit and a day, like \"2 5\".\n");
        printf("  Habits are 1 to %d, days are 1 to %d.\n", HABITS, DAYS);
        return;
    }

    done[h][d] = !done[h][d];
}

static void clear_week(void)
{
    int h;
    int d;

    for (h = 0; h < HABITS; h++) {
        for (d = 0; d < DAYS; d++) {
            done[h][d] = 0;
        }
    }

    printf("  Week cleared.\n");
}

static void print_menu(void)
{
    printf("  Type \"habit day\" to fill a square, like \"1 3\".\n");
    printf("  C) Clear the week   Q) Quit\n");
    printf("  > ");
}

int main(void)
{
    char line[MAX_LINE];

    printf("\n  HABIT STREAK GRID\n");
    printf("  Fill a square when you do the thing. That is all.\n");

    for (;;) {
        show_grid();
        show_summary();
        print_menu();

        if (fgets(line, (int)sizeof line, stdin) == NULL) {
            printf("\n  Bye.\n\n");
            return 0;
        }

        trim_newline(line);

        if (line[0] == 'Q' || line[0] == 'q') {
            printf("\n  Bye.\n\n");
            return 0;
        }

        printf("\n");

        if (line[0] == 'C' || line[0] == 'c') {
            clear_week();
        } else {
            toggle(line);
        }
    }
}
