/* Reading Reflow - Bonus Project 06
 *
 * Long lines of dense text are hard to track across. This reads
 * whatever you feed it and rewrites it in short lines with a
 * blank line every few, so your eyes always know where they are.
 *
 *   reflow < article.txt
 *   reflow < article.txt > easier.txt
 *
 * The input can be any size, so it is read into a buffer that
 * GROWS as needed rather than a fixed array that might be too
 * small - which is the point of the chapter.
 */

#define _CRT_SECURE_NO_WARNINGS

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define LINE_WIDTH 56
#define CHUNK_LINES 4
#define START_CAPACITY 256

/* Reads all of a stream into one malloc'd string.
 *
 * The buffer starts small and doubles whenever it fills. Doubling
 * rather than adding a fixed amount is what keeps this fast: a
 * million characters needs about twenty reallocs, not a million.
 *
 * Returns NULL if memory ran out. The caller must free the result.
 */
static char *read_all(FILE *input, size_t *out_length)
{
    size_t capacity = START_CAPACITY;
    size_t length = 0;
    char *buffer = malloc(capacity);
    char *bigger;
    int c;

    if (buffer == NULL) {
        return NULL;
    }

    while ((c = fgetc(input)) != EOF) {
        /* Keep one byte spare so the terminator always fits. */
        if (length + 1 >= capacity) {
            capacity *= 2;
            bigger = realloc(buffer, capacity);

            if (bigger == NULL) {
                free(buffer);       /* realloc failed - the old
                                     * buffer is still ours to free */
                return NULL;
            }

            buffer = bigger;
        }

        buffer[length] = (char)c;
        length++;
    }

    buffer[length] = '\0';
    *out_length = length;
    return buffer;
}

/* Length of the word starting at text, up to the next space. */
static size_t word_length(const char *text)
{
    size_t n = 0;

    while (text[n] != '\0' && !isspace((unsigned char)text[n])) {
        n++;
    }

    return n;
}

/* Prints the text in short lines, breaking only between words,
 * with a blank line every CHUNK_LINES so the page has rhythm. */
static void reflow(const char *text)
{
    size_t at = 0;
    int used = 0;          /* characters on the current line */
    int lines = 0;
    size_t word;

    while (text[at] != '\0') {
        if (isspace((unsigned char)text[at])) {
            at++;
            continue;
        }

        word = word_length(text + at);

        /* A word that would overflow starts a new line instead of
         * being cut in half. */
        if (used > 0 && used + 1 + (int)word > LINE_WIDTH) {
            printf("\n");
            used = 0;
            lines++;

            if (lines % CHUNK_LINES == 0) {
                printf("\n");
            }
        }

        if (used > 0) {
            printf(" ");
            used++;
        }

        printf("%.*s", (int)word, text + at);
        used += (int)word;
        at += word;
    }

    if (used > 0) {
        printf("\n");
    }
}

static void report(size_t length)
{
    printf("\n  ------------------------------------------------------\n");
    printf("  %lu characters reflowed to %d columns, ",
           (unsigned long)length, LINE_WIDTH);
    printf("blank line every %d.\n\n", CHUNK_LINES);
}

/* Waits for Enter, so a window opened by double-clicking does not
 * vanish before the reflowed text can be read. The message goes to
 * stderr, not stdout, so it never ends up inside a file when you
 * redirect the output with  >  . clearerr lets the wait work even
 * after stdin has already reached its end. */
static void wait_for_enter(void)
{
    fprintf(stderr, "  Press Enter to close. ");
    clearerr(stdin);
    (void)getchar();
}

int main(void)
{
    size_t length = 0;
    char *text;

    printf("\n  READING REFLOW\n");
    printf("  Paste or pipe text in. To finish, press Enter to start a fresh\n");
    printf("  line, then Ctrl+Z and Enter (Windows) or Ctrl+D (Linux and macOS).\n\n");

    text = read_all(stdin, &length);

    if (text == NULL) {
        printf("  Out of memory reading the input.\n\n");
        wait_for_enter();
        return 1;
    }

    if (length == 0) {
        printf("  Nothing to reflow.\n\n");
        free(text);
        wait_for_enter();
        return 0;
    }

    printf("  ------------------------------------------------------\n\n");
    reflow(text);
    report(length);

    /* One malloc, one free. */
    free(text);
    wait_for_enter();
    return 0;
}
