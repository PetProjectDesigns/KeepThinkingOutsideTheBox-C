/* Word-Count Focus Pad - Project 03
 *
 * Type until you are done, start a fresh line with Enter, then press
 * Ctrl+Z and Enter on Windows, or Ctrl+D on Linux and macOS. It counts
 * what you wrote and shows how close you got to your target.
 *
 * You can also feed it a file:  app < notes.txt
 */

#define _CRT_SECURE_NO_WARNINGS

#include <ctype.h>
#include <stdio.h>
#include <string.h>

#define TARGET_WORDS 200
#define BAR_WIDTH 30

/* Everything the pad counts, gathered in one place. */
struct Counts {
    long words;
    long letters;
    long sentences;
    long lines;
};

/* Walks the text one character at a time.
 *
 * in_word remembers whether the previous character was part of a
 * word. A word is counted at the moment we step from "not in a
 * word" to "in a word", which counts runs of spaces correctly
 * however many there are.
 */
static void count_text(FILE *input, struct Counts *counts)
{
    int c;
    int in_word = 0;

    counts->words = 0;
    counts->letters = 0;
    counts->sentences = 0;
    counts->lines = 0;

    while ((c = fgetc(input)) != EOF) {
        if (c == '\n') {
            counts->lines++;
        }

        if (c == '.' || c == '!' || c == '?') {
            counts->sentences++;
        }

        if (isspace(c)) {
            in_word = 0;
        } else {
            counts->letters++;

            if (!in_word) {
                in_word = 1;
                counts->words++;
            }
        }
    }
}

static void draw_bar(long words, long target)
{
    long filled = target > 0 ? words * BAR_WIDTH / target : 0;
    long percent = target > 0 ? words * 100 / target : 0;
    int i;

    if (filled > BAR_WIDTH) {
        filled = BAR_WIDTH;
    }
    if (percent > 100) {
        percent = 100;
    }

    printf("  [");
    for (i = 0; i < BAR_WIDTH; i++) {
        printf(i < filled ? "#" : "-");
    }
    printf("]  %ld%%\n", percent);
}

/* Average words per sentence, as a readable line. */
static void print_shape(const struct Counts *counts)
{
    if (counts->sentences == 0) {
        printf("  No full stops yet - that is allowed.\n");
        return;
    }

    printf("  About %ld words per sentence.\n",
           counts->words / counts->sentences);
}

/* Waits for Enter, so a window opened by double-clicking does not
 * vanish the instant the report is shown. stdin has already reached
 * its end, so clearerr resets that before reading again. */
static void wait_for_enter(void)
{
    printf("  Press Enter to close. ");
    fflush(stdout);
    clearerr(stdin);
    (void)getchar();
}

int main(void)
{
    struct Counts counts;

    printf("\n  WORD-COUNT FOCUS PAD\n");
    printf("  Type away. To finish, press Enter to start a fresh line, then\n");
    printf("  Ctrl+Z and Enter (Windows) or Ctrl+D (Linux and macOS).\n\n");

    count_text(stdin, &counts);

    printf("\n");
    printf("  ------------------------------------------\n");
    printf("  %ld words\n", counts.words);
    printf("  %ld letters (spaces not counted)\n", counts.letters);
    printf("  %ld sentences\n", counts.sentences);
    printf("  %ld lines\n", counts.lines);
    printf("  ------------------------------------------\n");
    printf("\n");

    draw_bar(counts.words, TARGET_WORDS);

    if (counts.words >= TARGET_WORDS) {
        printf("  Target of %d reached. Done for today.\n", TARGET_WORDS);
    } else {
        printf("  %ld to go until %d.\n",
               TARGET_WORDS - counts.words, TARGET_WORDS);
    }

    print_shape(&counts);
    printf("\n");
    wait_for_enter();

    return 0;
}
