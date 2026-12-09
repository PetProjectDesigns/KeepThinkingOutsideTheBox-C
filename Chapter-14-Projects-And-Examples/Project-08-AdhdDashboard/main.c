/* main.c - Project 08, the capstone
 *
 * The program's face. It asks, it prints, and it hands the work
 * to dashboard.c. Nothing in here knows how a task is stored or
 * what the save file looks like.
 *
 * Build it with BOTH source files:
 *     gcc -Wall -Wextra -o dashboard main.c dashboard.c
 */

#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "dashboard.h"

#define MAX_LINE 100

static Dashboard board;

static void trim_newline(char *text)
{
    text[strcspn(text, "\r\n")] = '\0';
}

static int ask_number(const char *prompt, int low, int high, int fallback)
{
    char line[MAX_LINE];
    char *end;
    long value;

    for (;;) {
        printf("  %s (%d-%d, Enter for %d): ", prompt, low, high, fallback);

        if (fgets(line, (int)sizeof line, stdin) == NULL) {
            return fallback;
        }

        trim_newline(line);

        if (line[0] == '\0') {
            return fallback;
        }

        value = strtol(line, &end, 10);

        while (*end == ' ' || *end == '\t') {
            end++;
        }

        if (end != line && *end == '\0' && value >= low && value <= high) {
            return (int)value;
        }

        printf("  A number from %d to %d, please.\n", low, high);
    }
}

static void show_today(void)
{
    printf("\n  TODAY\n");

    if (board.one_thing[0] == '\0') {
        printf("    (nothing set - press T)\n");
    } else {
        printf("    %s\n", board.one_thing);
    }
}

static void show_tasks(void)
{
    int i;

    printf("\n  TASKS (%d, %d urgent)\n", board.task_count,
           dashboard_urgent_count(&board));

    if (board.task_count == 0) {
        printf("    (none - press A)\n");
        return;
    }

    for (i = 0; i < board.task_count; i++) {
        printf("   %2d. %-8s %s\n", i + 1,
               priority_name(board.tasks[i].priority),
               board.tasks[i].title);
    }
}

static void show_readings(void)
{
    int i;
    int start = board.reading_count - 3;

    printf("\n  ENERGY (%d logged)\n", board.reading_count);

    if (board.reading_count == 0) {
        printf("    (none - press L)\n");
        return;
    }

    if (start < 0) {
        start = 0;
    }

    for (i = start; i < board.reading_count; i++) {
        printf("    %s  energy %d  mood %d\n", board.readings[i].day,
               board.readings[i].energy, board.readings[i].mood);
    }

    printf("    average energy %.1f, average mood %.1f\n",
           dashboard_average_energy(&board),
           dashboard_average_mood(&board));
}

static void set_one_thing(void)
{
    char line[MAX_LINE];

    printf("  What is the ONE thing that would make today a win?\n  > ");

    if (fgets(line, (int)sizeof line, stdin) == NULL) {
        return;
    }

    trim_newline(line);

    if (line[0] == '\0') {
        printf("\n  Nothing typed, nothing set.\n");
        return;
    }

    strncpy(board.one_thing, line, MAX_ONE_THING - 1);
    board.one_thing[MAX_ONE_THING - 1] = '\0';
}

static void add_task(void)
{
    char line[MAX_LINE];
    int priority;

    printf("  Task: ");

    if (fgets(line, (int)sizeof line, stdin) == NULL) {
        return;
    }

    trim_newline(line);

    if (line[0] == '\0') {
        printf("\n  Nothing typed, nothing added.\n");
        return;
    }

    priority = ask_number("Priority: 1 NOW, 2 SOON, 3 SOMEDAY", 1, 3, 2);

    if (!dashboard_add_task(&board, line, priority)) {
        printf("\n  The task list is full.\n");
    }
}

static void log_reading(void)
{
    char day[DATE_LEN];
    int energy;
    int mood;

    today_iso(day, sizeof day);
    printf("  Logging %s\n", day);

    energy = ask_number("Energy", 1, 5, 3);
    mood = ask_number("Mood", 1, 5, 3);

    if (!dashboard_add_reading(&board, day, energy, mood)) {
        printf("\n  The journal is full.\n");
    }
}

static void save_and_report(void)
{
    if (dashboard_save(&board)) {
        printf("  Saved to %s\n", SAVE_FILE);
    } else {
        printf("  Could not write %s\n", SAVE_FILE);
    }
}

static void print_menu(void)
{
    printf("\n  T) Today's one thing   A) Add task   S) Sort tasks\n");
    printf("  D2) Task 2 done        L) Log energy  Q) Save and quit\n");
    printf("  > ");
}

/* Waits for Enter, so a window opened by double-clicking does not
 * vanish before the last message can be read. clearerr lets the wait
 * work even after stdin has already reached its end. */
static void wait_for_enter(void)
{
    printf("  Press Enter to close. ");
    fflush(stdout);
    clearerr(stdin);
    (void)getchar();
}

int main(void)
{
    char line[MAX_LINE];

    dashboard_clear(&board);

    printf("\n  MY ADHD DASHBOARD\n");
    printf("  One window on the things that fall out of your head.\n\n");

    if (dashboard_load(&board)) {
        printf("  Loaded %d tasks and %d readings from %s\n",
               board.task_count, board.reading_count, SAVE_FILE);
    } else {
        printf("  New dashboard. It will be saved to %s\n", SAVE_FILE);
    }

    for (;;) {
        show_today();
        show_tasks();
        show_readings();
        print_menu();

        if (fgets(line, (int)sizeof line, stdin) == NULL) {
            printf("\n");
            save_and_report();
            printf("  Bye.\n\n");
            wait_for_enter();
            return 0;
        }

        trim_newline(line);
        printf("\n");

        if (line[0] == 'Q' || line[0] == 'q') {
            save_and_report();
            printf("  Bye.\n\n");
            wait_for_enter();
            return 0;
        } else if (line[0] == 'T' || line[0] == 't') {
            set_one_thing();
        } else if (line[0] == 'A' || line[0] == 'a') {
            add_task();
        } else if (line[0] == 'S' || line[0] == 's') {
            dashboard_sort_tasks(&board);
            printf("  Sorted: urgent first.\n");
        } else if (line[0] == 'L' || line[0] == 'l') {
            log_reading();
        } else if (line[0] == 'D' || line[0] == 'd') {
            if (!dashboard_remove_task(&board, atoi(line + 1))) {
                printf("  There is no task %s.\n", line + 1);
            }
        } else {
            printf("  Type T, A, S, L, D with a number, or Q.\n");
        }
    }
}
