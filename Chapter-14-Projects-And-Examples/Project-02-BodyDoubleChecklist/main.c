/* Body-Double Checklist - Project 02
 *
 * The steps for getting started, held outside your head.
 * Tick them off and watch the bar fill.
 *
 * Note how the steps live in TWO arrays that must stay lined up:
 * step_text[3] and step_done[3] describe the same step. That works,
 * and it is exactly the arrangement Project 05 replaces with a struct.
 */

#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STEPS 20
#define MAX_TEXT 60
#define MAX_LINE 80
#define BAR_WIDTH 30

/* The two parallel arrays, and the count that applies to both. */
static char step_text[MAX_STEPS][MAX_TEXT];
static int step_done[MAX_STEPS];
static int step_count;

static void add_step(const char *text)
{
    if (step_count >= MAX_STEPS) {
        printf("  The list is full at %d steps.\n", MAX_STEPS);
        return;
    }

    /* strncpy will not write past the end of the buffer, but it
     * also will not add the terminator if the text exactly fills
     * it - so we place the terminator ourselves. */
    strncpy(step_text[step_count], text, MAX_TEXT - 1);
    step_text[step_count][MAX_TEXT - 1] = '\0';
    step_done[step_count] = 0;
    step_count++;
}

static void load_starting_steps(void)
{
    add_step("Clear the desk surface");
    add_step("Open the one file that matters");
    add_step("Put the phone in another room");
    add_step("Fill a glass of water");
    add_step("Set a timer for 20 minutes");
    add_step("Start badly, on purpose");
}

static int count_done(void)
{
    int i;
    int total = 0;

    for (i = 0; i < step_count; i++) {
        if (step_done[i]) {
            total++;
        }
    }

    return total;
}

static void draw_bar(int done, int total)
{
    int filled = total > 0 ? done * BAR_WIDTH / total : 0;
    int percent = total > 0 ? done * 100 / total : 0;
    int i;

    printf("  [");
    for (i = 0; i < BAR_WIDTH; i++) {
        printf(i < filled ? "#" : "-");
    }
    printf("]  %d of %d  -  %d%%\n", done, total, percent);
}

static void show_list(void)
{
    int i;
    int done = count_done();

    printf("\n");

    if (step_count == 0) {
        printf("  The list is empty. Add a step with A.\n\n");
        return;
    }

    for (i = 0; i < step_count; i++) {
        printf("  %2d. [%c] %s\n", i + 1,
               step_done[i] ? 'x' : ' ', step_text[i]);
    }

    printf("\n");
    draw_bar(done, step_count);

    if (done == step_count) {
        printf("  All done. That was the whole list.\n");
    }

    printf("\n");
}

/* Turns "3" into the array position 2, or -1 if it is not a
 * step number that exists. */
static int position_from_input(const char *text)
{
    int number = atoi(text);

    if (number < 1 || number > step_count) {
        return -1;
    }

    return number - 1;
}

static void toggle_step(const char *text)
{
    int at = position_from_input(text);

    if (at < 0) {
        printf("\n  There is no step %s.\n", text);
        return;
    }

    step_done[at] = !step_done[at];
}

static void reset_all(void)
{
    int i;

    for (i = 0; i < step_count; i++) {
        step_done[i] = 0;
    }

    printf("\n  All unticked. Ready for next time.\n");
}

static void read_and_add(void)
{
    char line[MAX_LINE];

    printf("  New step: ");

    if (fgets(line, (int)sizeof line, stdin) == NULL) {
        return;
    }

    line[strcspn(line, "\r\n")] = '\0';

    if (line[0] == '\0') {
        printf("\n  Nothing typed, nothing added.\n");
        return;
    }

    add_step(line);
}

static void print_menu(void)
{
    printf("  A) Add a step   R) Reset all   Q) Quit\n");
    printf("  Or type a step number to tick it off.\n");
    printf("  > ");
}

int main(void)
{
    char line[MAX_LINE];

    load_starting_steps();

    printf("\n  BODY-DOUBLE CHECKLIST\n");
    printf("  One step at a time. Tick as you go.\n");

    for (;;) {
        show_list();
        print_menu();

        if (fgets(line, (int)sizeof line, stdin) == NULL) {
            printf("\n  Bye.\n\n");
            return 0;
        }

        line[strcspn(line, "\r\n")] = '\0';

        if (line[0] == 'Q' || line[0] == 'q') {
            printf("\n  Bye.\n\n");
            return 0;
        } else if (line[0] == 'A' || line[0] == 'a') {
            read_and_add();
        } else if (line[0] == 'R' || line[0] == 'r') {
            reset_all();
        } else if (line[0] == '\0') {
            printf("\n  Type a number, or A, R or Q.\n");
        } else {
            toggle_step(line);
        }
    }
}
