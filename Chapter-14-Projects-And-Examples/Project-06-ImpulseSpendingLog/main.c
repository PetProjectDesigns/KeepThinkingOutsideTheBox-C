/* Impulse Spending Log - Project 06
 *
 * Write it down instead of buying it. Come back tomorrow. The
 * number at the bottom is what you did not spend by waiting.
 *
 * This is the file project: everything survives closing, because
 * it is written to spending-log.txt in the current folder.
 */

#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 60
#define MAX_NAME 34
#define MAX_LINE 100
#define SAVE_FILE "spending-log.txt"

typedef struct {
    char item[MAX_NAME];
    double cost;
    int bought;
} Purchase;

static Purchase items[MAX_ITEMS];
static int item_count;

static void trim_newline(char *text)
{
    text[strcspn(text, "\r\n")] = '\0';
}

/* Spaces would break the simple format used here, so they become
 * underscores on the way out and back again on the way in. */
static void spaces_to_underscores(char *text)
{
    size_t i;

    for (i = 0; text[i] != '\0'; i++) {
        if (text[i] == ' ') {
            text[i] = '_';
        }
    }
}

static void underscores_to_spaces(char *text)
{
    size_t i;

    for (i = 0; text[i] != '\0'; i++) {
        if (text[i] == '_') {
            text[i] = ' ';
        }
    }
}

static void add_item(const char *name, double cost, int bought)
{
    if (item_count >= MAX_ITEMS) {
        printf("\n  The log is full at %d items.\n", MAX_ITEMS);
        return;
    }

    strncpy(items[item_count].item, name, MAX_NAME - 1);
    items[item_count].item[MAX_NAME - 1] = '\0';
    items[item_count].cost = cost;
    items[item_count].bought = bought;
    item_count++;
}

static void remove_item(int at)
{
    int i;

    for (i = at; i < item_count - 1; i++) {
        items[i] = items[i + 1];
    }

    item_count--;
}

/* "1 item" but "2 items". Small, and the sort of wrongness that
 * makes software feel careless. */
static const char *item_word(int count)
{
    return count == 1 ? "item" : "items";
}

static void save_log(void)
{
    FILE *file = fopen(SAVE_FILE, "w");
    char safe[MAX_NAME];
    int i;

    /* fopen returns NULL when it cannot open the file. Using it
     * without checking is how C programs crash on a full disk. */
    if (file == NULL) {
        printf("  Could not write %s.\n", SAVE_FILE);
        return;
    }

    for (i = 0; i < item_count; i++) {
        strcpy(safe, items[i].item);
        spaces_to_underscores(safe);
        fprintf(file, "%s %.2f %d\n", safe, items[i].cost, items[i].bought);
    }

    fclose(file);
    printf("  Saved %d %s to %s\n", item_count,
           item_word(item_count), SAVE_FILE);
}

/* Reads the file back.
 *
 * The loop condition is the RESULT OF fscanf, not feof. fscanf
 * returns how many items it successfully read, so 3 means a whole
 * good line. Looping "while not feof" instead is the classic C
 * mistake: feof only becomes true AFTER a read has already failed,
 * so the last record gets processed twice.
 */
static void load_log(void)
{
    FILE *file = fopen(SAVE_FILE, "r");
    char name[MAX_NAME];
    double cost;
    int bought;
    int loaded = 0;

    if (file == NULL) {
        printf("  No log yet. It will be saved to %s\n", SAVE_FILE);
        return;
    }

    item_count = 0;

    while (fscanf(file, "%33s %lf %d", name, &cost, &bought) == 3) {
        underscores_to_spaces(name);
        add_item(name, cost, bought);
        loaded++;
    }

    fclose(file);
    printf("  Loaded %d %s from %s\n", loaded,
           item_word(loaded), SAVE_FILE);
}

static void show_log(void)
{
    int i;

    printf("\n");

    if (item_count == 0) {
        printf("  Nothing logged. Good.\n\n");
        return;
    }

    for (i = 0; i < item_count; i++) {
        printf("  %2d. [%c] %8.2f  %s\n", i + 1,
               items[i].bought ? 'X' : ' ',
               items[i].cost, items[i].item);
    }

    printf("\n");
}

static void show_summary(void)
{
    int i;
    double tempted = 0.0;
    double spent = 0.0;

    if (item_count == 0) {
        return;
    }

    for (i = 0; i < item_count; i++) {
        tempted += items[i].cost;

        if (items[i].bought) {
            spent += items[i].cost;
        }
    }

    printf("  Tempted by %.2f  -  actually spent %.2f\n", tempted, spent);
    printf("  Not spent, because you waited: %.2f\n\n", tempted - spent);
}

static int ask_cost(double *out)
{
    char line[MAX_LINE];
    char *end;
    double value;

    printf("  Cost: ");

    if (fgets(line, (int)sizeof line, stdin) == NULL) {
        return 0;
    }

    trim_newline(line);
    value = strtod(line, &end);

    while (*end == ' ' || *end == '\t') {
        end++;
    }

    if (end == line || *end != '\0' || value < 0.0) {
        printf("  That is not a cost. Try 12.99\n");
        return 0;
    }

    *out = value;
    return 1;
}

static void read_and_add(void)
{
    char line[MAX_LINE];
    double cost;

    printf("  Tempted by: ");

    if (fgets(line, (int)sizeof line, stdin) == NULL) {
        return;
    }

    trim_newline(line);

    if (line[0] == '\0') {
        printf("\n  Nothing typed, nothing logged.\n");
        return;
    }

    if (!ask_cost(&cost)) {
        return;
    }

    add_item(line, cost, 0);
    printf("\n  Logged. Now leave it for a day.\n");
}

static void handle_bought(const char *line)
{
    int number = atoi(line + 1);

    if (number < 1 || number > item_count) {
        printf("\n  There is no item %s.\n", line + 1);
        return;
    }

    items[number - 1].bought = !items[number - 1].bought;
}

static void handle_remove(const char *line)
{
    int number = atoi(line + 1);

    if (number < 1 || number > item_count) {
        printf("\n  There is no item %s.\n", line + 1);
        return;
    }

    remove_item(number - 1);
    printf("\n  Removed.\n");
}

static void print_menu(void)
{
    printf("  A) Log something   B2) Item 2 was bought\n");
    printf("  R2) Remove item 2  S) Save   Q) Save and quit\n");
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

    printf("\n  IMPULSE SPENDING LOG\n");
    printf("  Write it down first. Buy it later, if you still want it.\n\n");

    load_log();

    for (;;) {
        show_log();
        show_summary();
        print_menu();

        if (fgets(line, (int)sizeof line, stdin) == NULL) {
            printf("\n");
            save_log();
            printf("  Bye.\n\n");
            wait_for_enter();
            return 0;
        }

        trim_newline(line);

        if (line[0] == 'Q' || line[0] == 'q') {
            printf("\n");
            save_log();
            printf("  Bye.\n\n");
            wait_for_enter();
            return 0;
        } else if (line[0] == 'A' || line[0] == 'a') {
            read_and_add();
        } else if (line[0] == 'S' || line[0] == 's') {
            printf("\n");
            save_log();
        } else if (line[0] == 'B' || line[0] == 'b') {
            handle_bought(line);
        } else if (line[0] == 'R' || line[0] == 'r') {
            handle_remove(line);
        } else {
            printf("\n  Type A, B or R with a number, S, or Q.\n");
        }
    }
}
