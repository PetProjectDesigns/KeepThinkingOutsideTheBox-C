/* Brain Dump Board - Bonus Project 03
 *
 * Somewhere to put a thought the moment it arrives, so you can
 * stop holding it. Type anything to add it. Sort it out later.
 */

#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_THOUGHTS 50
#define MAX_TEXT 70
#define MAX_LINE 100

/* One grid of characters: 50 slots, each holding up to 69
 * characters and a terminator. */
static char thoughts[MAX_THOUGHTS][MAX_TEXT];
static int thought_count;

static void trim_newline(char *text)
{
    text[strcspn(text, "\r\n")] = '\0';
}

static int is_blank(const char *text)
{
    size_t i;

    for (i = 0; text[i] != '\0'; i++) {
        if (text[i] != ' ' && text[i] != '\t') {
            return 0;
        }
    }

    return 1;
}

static void add_thought(const char *text)
{
    if (thought_count >= MAX_THOUGHTS) {
        printf("\n  The board is full at %d. Clear some first.\n",
               MAX_THOUGHTS);
        return;
    }

    strncpy(thoughts[thought_count], text, MAX_TEXT - 1);
    thoughts[thought_count][MAX_TEXT - 1] = '\0';
    thought_count++;
}

/* Removing from the middle of an array means moving everything
 * after it down one place. There is no other way - the slots are
 * fixed and cannot be unlinked. */
static void remove_thought(int at)
{
    int i;

    for (i = at; i < thought_count - 1; i++) {
        strcpy(thoughts[i], thoughts[i + 1]);
    }

    thought_count--;
    thoughts[thought_count][0] = '\0';
}

static void show_board(void)
{
    int i;

    printf("\n");

    if (thought_count == 0) {
        printf("  The board is clear. Nice.\n\n");
        return;
    }

    for (i = 0; i < thought_count; i++) {
        printf("  %2d. %s\n", i + 1, thoughts[i]);
    }

    printf("\n");

    if (thought_count == 1) {
        printf("  1 thought parked.\n\n");
    } else {
        printf("  %d thoughts parked.\n\n", thought_count);
    }
}

/* Turns the text after "D" into a position, or -1 if there is
 * no such thought. */
static int position_after_d(const char *line)
{
    int number = atoi(line + 1);

    if (number < 1 || number > thought_count) {
        return -1;
    }

    return number - 1;
}

static void handle_delete(const char *line)
{
    int at = position_after_d(line);

    if (at < 0) {
        printf("\n  There is no thought %s.\n", line + 1);
        return;
    }

    printf("\n  Removed: %s\n", thoughts[at]);
    remove_thought(at);
}

static void print_menu(void)
{
    printf("  Type a thought to park it.\n");
    printf("  D3) Delete number 3   C) Clear all   Q) Quit\n");
    printf("  > ");
}

int main(void)
{
    char line[MAX_LINE];

    printf("\n  BRAIN DUMP BOARD\n");
    printf("  Get it out of your head. Sort it out later.\n");

    for (;;) {
        show_board();
        print_menu();

        if (fgets(line, (int)sizeof line, stdin) == NULL) {
            printf("\n  Bye.\n\n");
            return 0;
        }

        trim_newline(line);

        if (is_blank(line)) {
            printf("\n  Nothing typed, nothing parked.\n");
        } else if (strcmp(line, "Q") == 0 || strcmp(line, "q") == 0) {
            printf("\n  Bye.\n\n");
            return 0;
        } else if (strcmp(line, "C") == 0 || strcmp(line, "c") == 0) {
            thought_count = 0;
            printf("\n  Board cleared.\n");
        } else if (line[0] == 'D' || line[0] == 'd') {
            handle_delete(line);
        } else {
            add_thought(line);
        }
    }
}
