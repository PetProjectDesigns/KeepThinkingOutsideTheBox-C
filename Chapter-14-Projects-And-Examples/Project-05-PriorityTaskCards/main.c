/* Priority Task Cards - Project 05
 *
 * The milestone project. Everything a task needs to know about
 * itself lives in ONE struct, so a task moves as one thing.
 *
 * Compare Project 02, where the wording and the tick lived in two
 * separate arrays that had to be kept lined up by hand.
 */

#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CARDS 40
#define MAX_TITLE 46
#define MAX_LINE 100

/* One card. Three facts that belong together, named as one type. */
typedef struct {
    char title[MAX_TITLE];
    int priority;          /* 1 = NOW, 2 = SOON, 3 = SOMEDAY */
    int minutes;
} Card;

static Card cards[MAX_CARDS];
static int card_count;

static void trim_newline(char *text)
{
    text[strcspn(text, "\r\n")] = '\0';
}

static const char *priority_name(int priority)
{
    switch (priority) {
    case 1:
        return "NOW";
    case 2:
        return "SOON";
    default:
        return "SOMEDAY";
    }
}

static void add_card(const char *title, int priority, int minutes)
{
    if (card_count >= MAX_CARDS) {
        printf("\n  The board is full at %d cards.\n", MAX_CARDS);
        return;
    }

    /* One assignment per field, into one slot. Nothing else in the
     * program has to be kept in step with this. */
    strncpy(cards[card_count].title, title, MAX_TITLE - 1);
    cards[card_count].title[MAX_TITLE - 1] = '\0';
    cards[card_count].priority = priority;
    cards[card_count].minutes = minutes;
    card_count++;
}

/* Removing a card moves whole structs, not three separate things.
 * The assignment copies every field at once. */
static void remove_card(int at)
{
    int i;

    for (i = at; i < card_count - 1; i++) {
        cards[i] = cards[i + 1];
    }

    card_count--;
}

/* Negative when a comes first, positive when b does. Urgent first,
 * and within the same urgency, the quickest job first. */
static int compare_cards(const Card *a, const Card *b)
{
    if (a->priority != b->priority) {
        return a->priority - b->priority;
    }

    return a->minutes - b->minutes;
}

/* A plain selection sort. Swapping two Cards is one line, because
 * a struct assignment copies the whole thing. */
static void sort_cards(void)
{
    int i;
    int j;
    int best;
    Card temp;

    for (i = 0; i < card_count - 1; i++) {
        best = i;

        for (j = i + 1; j < card_count; j++) {
            if (compare_cards(&cards[j], &cards[best]) < 0) {
                best = j;
            }
        }

        if (best != i) {
            temp = cards[i];
            cards[i] = cards[best];
            cards[best] = temp;
        }
    }
}

static void show_cards(void)
{
    int i;

    printf("\n");

    if (card_count == 0) {
        printf("  No cards. Enjoy it while it lasts.\n\n");
        return;
    }

    for (i = 0; i < card_count; i++) {
        printf("  %2d. %-8s %-*s %3d min\n", i + 1,
               priority_name(cards[i].priority),
               MAX_TITLE - 1, cards[i].title, cards[i].minutes);
    }

    printf("\n");
}

static void show_summary(void)
{
    int i;
    int now_count = 0;
    int now_minutes = 0;
    int all_minutes = 0;

    if (card_count == 0) {
        return;
    }

    for (i = 0; i < card_count; i++) {
        all_minutes += cards[i].minutes;

        if (cards[i].priority == 1) {
            now_count++;
            now_minutes += cards[i].minutes;
        }
    }

    printf("  %d cards, %d minutes in total.\n", card_count, all_minutes);
    printf("  %d marked NOW - that is %d minutes of actually urgent.\n\n",
           now_count, now_minutes);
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

        printf("  Not a number between %d and %d. Try again.\n", low, high);
    }
}

static void read_and_add(void)
{
    char line[MAX_LINE];
    int priority;
    int minutes;

    printf("  Card title: ");

    if (fgets(line, (int)sizeof line, stdin) == NULL) {
        return;
    }

    trim_newline(line);

    if (line[0] == '\0') {
        printf("\n  Nothing typed, nothing added.\n");
        return;
    }

    priority = ask_number("Priority: 1 NOW, 2 SOON, 3 SOMEDAY", 1, 3, 2);
    minutes = ask_number("Minutes", 5, 480, 15);

    add_card(line, priority, minutes);
}

static void handle_done(const char *line)
{
    int number = atoi(line + 1);

    if (number < 1 || number > card_count) {
        printf("\n  There is no card %s.\n", line + 1);
        return;
    }

    printf("\n  Done: %s\n", cards[number - 1].title);
    remove_card(number - 1);
}

static void print_menu(void)
{
    printf("  A) Add a card   S) Sort by priority\n");
    printf("  D3) Card 3 is done   Q) Quit\n");
    printf("  > ");
}

int main(void)
{
    char line[MAX_LINE];

    add_card("Reply to the landlord", 1, 10);
    add_card("Book the dentist", 2, 15);
    add_card("Sort the photo backlog", 3, 120);
    add_card("Renew the car insurance", 1, 30);

    printf("\n  PRIORITY TASK CARDS\n");
    printf("  Everything is not equally urgent. Say so once, here.\n");

    for (;;) {
        show_cards();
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
        } else if (line[0] == 'A' || line[0] == 'a') {
            read_and_add();
        } else if (line[0] == 'S' || line[0] == 's') {
            sort_cards();
            printf("\n  Sorted: urgent first, quickest first within that.\n");
        } else if (line[0] == 'D' || line[0] == 'd') {
            handle_done(line);
        } else {
            printf("\n  Type A, S, D followed by a number, or Q.\n");
        }
    }
}
