/* Stuck-Point Spinner - Bonus Project 02
 *
 * Stuck? Do not decide. Pick a category and let the spinner
 * choose one small thing for you to do next.
 */

#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LINE 64
#define OPTIONS_PER_SET 6

/* Three fixed sets of suggestions. An array of pointers to text
 * that never changes, which is what const char * means here. */
static const char *tiny_starts[OPTIONS_PER_SET] = {
    "Set a 5 minute timer and just open the file",
    "Write one bad sentence on purpose",
    "Tidy only the thing directly in front of you",
    "Say the next step out loud, then do that",
    "Do the boring half first, badly",
    "Put on one song and start when it starts"
};

static const char *body_resets[OPTIONS_PER_SET] = {
    "Drink a full glass of water",
    "Stand up and stretch your arms overhead",
    "Walk to the furthest window and look out",
    "Ten slow breaths, counting each one",
    "Wash your face with cold water",
    "Step outside for two minutes"
};

static const char *brain_breaks[OPTIONS_PER_SET] = {
    "Put everything on paper, no order needed",
    "Text one person a single sentence",
    "Pick the smallest task and finish it fully",
    "Set a timer for 10 minutes of nothing",
    "Change rooms and take only one task",
    "Do the thing you have rescheduled twice"
};

/* Turns a menu choice into the matching set of suggestions.
 * Returns NULL when the choice is not one of the three. */
static const char **set_for_choice(int choice)
{
    switch (choice) {
    case 1:
        return tiny_starts;
    case 2:
        return body_resets;
    case 3:
        return brain_breaks;
    default:
        return NULL;
    }
}

static const char *name_for_choice(int choice)
{
    switch (choice) {
    case 1:
        return "Tiny Start";
    case 2:
        return "Body Reset";
    case 3:
        return "Brain Break";
    default:
        return "Unknown";
    }
}

static void print_menu(void)
{
    printf("\n");
    printf("  1) Tiny Start    - I cannot begin\n");
    printf("  2) Body Reset    - I am wired or stuck in the chair\n");
    printf("  3) Brain Break   - Everything is noise\n");
    printf("  L) List a whole set\n");
    printf("  Q) Quit\n");
    printf("  > ");
}

static void spin(int choice)
{
    const char **set = set_for_choice(choice);
    int pick = rand() % OPTIONS_PER_SET;

    printf("\n  %s says:\n", name_for_choice(choice));
    printf("  >> %s\n", set[pick]);
    printf("\n  That is the one. No re-spinning.\n");
}

static void list_set(int choice)
{
    const char **set = set_for_choice(choice);
    int i;

    printf("\n  %s - all %d options:\n", name_for_choice(choice),
           OPTIONS_PER_SET);

    for (i = 0; i < OPTIONS_PER_SET; i++) {
        printf("   %d. %s\n", i + 1, set[i]);
    }
}

/* Reads a line and hands back its first character, upper-cased.
 * Returns 0 when the input has run out. */
static int read_choice(char *line, size_t size)
{
    if (fgets(line, (int)size, stdin) == NULL) {
        return 0;
    }

    line[strcspn(line, "\r\n")] = '\0';
    return 1;
}

/* Handles the "L" command, which needs a second question. */
static void handle_list(void)
{
    char line[MAX_LINE];
    int choice;

    printf("  Which set (1-3)? ");

    if (!read_choice(line, sizeof line)) {
        return;
    }

    choice = atoi(line);

    if (set_for_choice(choice) == NULL) {
        printf("  There is no set %s.\n", line);
        return;
    }

    list_set(choice);
}

int main(void)
{
    char line[MAX_LINE];

    /* Seed once, at the start. Seeding inside the loop would
     * make the same second produce the same suggestion. */
    srand((unsigned int)time(NULL));

    printf("\n  STUCK-POINT SPINNER\n");
    printf("  Whatever it lands on, that is the one.\n");

    for (;;) {
        print_menu();

        if (!read_choice(line, sizeof line)) {
            printf("\n  Bye.\n\n");
            return 0;
        }

        if (line[0] == 'Q' || line[0] == 'q') {
            printf("\n  Bye.\n\n");
            return 0;
        }

        if (line[0] == 'L' || line[0] == 'l') {
            handle_list();
            continue;
        }

        if (set_for_choice(atoi(line)) != NULL) {
            spin(atoi(line));
        } else {
            printf("\n  Pick 1, 2, 3, L or Q.\n");
        }
    }
}
