/* Energy And Mood Journal - Bonus Project 05
 *
 * Two numbers a day, and only two, because a journal that asks
 * for a paragraph gets filled in twice. The pattern shows up in
 * about a fortnight.
 *
 * Records are APPENDED to mood-journal.txt, so the file only ever
 * grows and an old entry cannot be lost by a bad save.
 */

#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ENTRIES 400
#define DATE_LEN 11        /* "2026-07-31" plus the terminator */
#define NOTE_LEN 40
#define MAX_LINE 100
#define CHART_WIDTH 20
#define SAVE_FILE "mood-journal.txt"

typedef struct {
    char day[DATE_LEN];
    int energy;
    int mood;
    char note[NOTE_LEN];
} Entry;

static Entry entries[MAX_ENTRIES];
static int entry_count;

static void trim_newline(char *text)
{
    text[strcspn(text, "\r\n")] = '\0';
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

static void spaces_to_underscores(char *text)
{
    size_t i;

    for (i = 0; text[i] != '\0'; i++) {
        if (text[i] == ' ') {
            text[i] = '_';
        }
    }
}

/* Writes today's date as 2026-07-31. Sorting text in that form
 * also puts it in date order, which is a useful accident. */
static void today_iso(char *buffer, size_t size)
{
    time_t now = time(NULL);
    struct tm *local = localtime(&now);

    if (local == NULL) {
        strncpy(buffer, "0000-00-00", size - 1);
        buffer[size - 1] = '\0';
        return;
    }

    strftime(buffer, size, "%Y-%m-%d", local);
}

static void add_entry(const char *day, int energy, int mood, const char *note)
{
    if (entry_count >= MAX_ENTRIES) {
        printf("  The journal is full at %d entries.\n", MAX_ENTRIES);
        return;
    }

    strncpy(entries[entry_count].day, day, DATE_LEN - 1);
    entries[entry_count].day[DATE_LEN - 1] = '\0';
    entries[entry_count].energy = energy;
    entries[entry_count].mood = mood;
    strncpy(entries[entry_count].note, note, NOTE_LEN - 1);
    entries[entry_count].note[NOTE_LEN - 1] = '\0';
    entry_count++;
}

/* Opened with "a" - append. Everything already in the file stays
 * where it is and the new record goes on the end. */
static void append_entry(const Entry *entry)
{
    FILE *file = fopen(SAVE_FILE, "a");
    char safe[NOTE_LEN];

    if (file == NULL) {
        printf("  Could not write %s.\n", SAVE_FILE);
        return;
    }

    strcpy(safe, entry->note);

    if (safe[0] == '\0') {
        strcpy(safe, "-");
    }

    spaces_to_underscores(safe);
    fprintf(file, "%s %d %d %s\n", entry->day, entry->energy,
            entry->mood, safe);
    fclose(file);
}

static void load_journal(void)
{
    FILE *file = fopen(SAVE_FILE, "r");
    char day[DATE_LEN];
    char note[NOTE_LEN];
    int energy;
    int mood;

    if (file == NULL) {
        printf("  No journal yet. It will be saved to %s\n", SAVE_FILE);
        return;
    }

    /* Loop on what fscanf actually converted, never on feof. */
    while (fscanf(file, "%10s %d %d %39s", day, &energy, &mood, note) == 4) {
        underscores_to_spaces(note);

        if (strcmp(note, "-") == 0) {
            note[0] = '\0';
        }

        add_entry(day, energy, mood, note);
    }

    fclose(file);
    printf("  Loaded %d %s from %s\n", entry_count,
           entry_count == 1 ? "day" : "days", SAVE_FILE);
}

/* One row of the chart: a label, then a bar of that many blocks. */
static void chart_row(const char *label, int score)
{
    int i;

    printf("  %-8s ", label);

    for (i = 0; i < CHART_WIDTH; i++) {
        if (i < score * CHART_WIDTH / 5) {
            printf("#");
        } else {
            printf(".");
        }
    }

    printf("  %d\n", score);
}

static void show_recent(int how_many)
{
    int start = entry_count - how_many;
    int i;

    if (start < 0) {
        start = 0;
    }

    printf("\n");

    if (entry_count == 0) {
        printf("  No entries yet. Press L to log today.\n\n");
        return;
    }

    for (i = start; i < entry_count; i++) {
        printf("  %s\n", entries[i].day);
        chart_row("energy", entries[i].energy);
        chart_row("mood", entries[i].mood);

        if (entries[i].note[0] != '\0') {
            printf("           %s\n", entries[i].note);
        }

        printf("\n");
    }
}

static double average_energy(void)
{
    int i;
    double total = 0.0;

    if (entry_count == 0) {
        return 0.0;
    }

    for (i = 0; i < entry_count; i++) {
        total += entries[i].energy;
    }

    return total / entry_count;
}

static double average_mood(void)
{
    int i;
    double total = 0.0;

    if (entry_count == 0) {
        return 0.0;
    }

    for (i = 0; i < entry_count; i++) {
        total += entries[i].mood;
    }

    return total / entry_count;
}

static void show_summary(void)
{
    if (entry_count == 0) {
        return;
    }

    printf("  %d %s logged  -  average energy %.1f, average mood %.1f\n\n",
           entry_count, entry_count == 1 ? "day" : "days",
           average_energy(), average_mood());
}

static int ask_score(const char *label)
{
    char line[MAX_LINE];
    char *end;
    long value;

    for (;;) {
        printf("  %s (1-5, Enter for 3): ", label);

        if (fgets(line, (int)sizeof line, stdin) == NULL) {
            return 3;
        }

        trim_newline(line);

        if (line[0] == '\0') {
            return 3;
        }

        value = strtol(line, &end, 10);

        while (*end == ' ' || *end == '\t') {
            end++;
        }

        if (end != line && *end == '\0' && value >= 1 && value <= 5) {
            return (int)value;
        }

        printf("  A number from 1 to 5, please.\n");
    }
}

static void log_today(void)
{
    char day[DATE_LEN];
    char note[NOTE_LEN];
    int energy;
    int mood;

    today_iso(day, sizeof day);
    printf("\n  Logging %s\n", day);

    energy = ask_score("Energy");
    mood = ask_score("Mood");

    printf("  One line about today (Enter to skip): ");

    if (fgets(note, (int)sizeof note, stdin) == NULL) {
        note[0] = '\0';
    }

    trim_newline(note);

    add_entry(day, energy, mood, note);
    append_entry(&entries[entry_count - 1]);
    printf("\n  Logged.\n");
}

static void print_menu(void)
{
    printf("  L) Log today   A) Show all   Q) Quit\n");
    printf("  > ");
}

int main(void)
{
    char line[MAX_LINE];
    int show_all = 0;

    printf("\n  ENERGY AND MOOD JOURNAL\n");
    printf("  Two numbers a day. The pattern shows up in a fortnight.\n\n");

    load_journal();

    for (;;) {
        show_recent(show_all ? entry_count : 5);
        show_summary();
        print_menu();

        if (fgets(line, (int)sizeof line, stdin) == NULL) {
            printf("\n  Bye.\n\n");
            return 0;
        }

        trim_newline(line);
        show_all = 0;

        if (line[0] == 'Q' || line[0] == 'q') {
            printf("\n  Bye.\n\n");
            return 0;
        } else if (line[0] == 'L' || line[0] == 'l') {
            log_today();
        } else if (line[0] == 'A' || line[0] == 'a') {
            show_all = 1;
        } else {
            printf("\n  Type L, A or Q.\n");
        }
    }
}
