/* Today's One Thing - Bonus Project 01
 *
 * Asks for the single most important thing today, then prints it
 * back as a card you can leave on the screen.
 */

/* Microsoft's compiler warns about several perfectly standard C
 * functions. This line turns that off. Every other compiler
 * simply ignores it. */
#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <string.h>
#include <time.h>

#define MAX_THING 80
#define CARD_WIDTH 60

/* Removes the newline that fgets leaves on the end of the line. */
static void trim_newline(char *text)
{
    text[strcspn(text, "\r\n")] = '\0';
}

/* Returns 1 when the text is empty or is nothing but spaces. */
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

/* Prints one line of the card, padded out to the full width. */
static void print_padded(const char *text)
{
    int gap = CARD_WIDTH - 4 - (int)strlen(text);

    if (gap < 0) {
        gap = 0;
    }

    printf("| %s%*s |\n", text, gap, "");
}

static void print_rule(void)
{
    int i;

    printf("+");
    for (i = 0; i < CARD_WIDTH - 2; i++) {
        printf("-");
    }
    printf("+\n");
}

/* Waits for Enter, so a window opened by double-clicking does not
 * vanish the instant the card is drawn. */
static void wait_for_enter(void)
{
    printf("  Press Enter to close. ");
    fflush(stdout);
    (void)getchar();
}

/* Fills buffer with today's date, e.g. "Wednesday, 04 March 2026". */
static void todays_date(char *buffer, size_t size)
{
    time_t now = time(NULL);
    struct tm *local = localtime(&now);

    if (local == NULL) {
        buffer[0] = '\0';
        return;
    }

    strftime(buffer, size, "%A, %d %B %Y", local);
}

int main(void)
{
    char thing[MAX_THING];
    char date[64];

    todays_date(date, sizeof date);

    printf("\n");
    printf("  %s\n", date);
    printf("\n");
    printf("  What is the ONE thing that would make today a win?\n");
    printf("  > ");

    if (fgets(thing, (int)sizeof thing, stdin) == NULL) {
        printf("\n  Nothing entered. That is allowed too.\n\n");
        return 0;
    }

    trim_newline(thing);

    if (is_blank(thing)) {
        printf("\n  Nothing entered. That is allowed too.\n\n");
        wait_for_enter();
        return 0;
    }

    printf("\n");
    print_rule();
    print_padded("");
    print_padded("  TODAY, THIS IS THE WIN");
    print_padded("");
    print_padded(thing);
    print_padded("");
    print_rule();
    printf("\n");
    printf("  Everything else is optional.\n\n");
    wait_for_enter();

    return 0;
}
