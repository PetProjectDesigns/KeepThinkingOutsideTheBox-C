/* dashboard.c - Project 08
 *
 * All the knowing. Nothing in this file prints a menu or reads a
 * keypress - it works on a Dashboard and hands answers back.
 *
 * That separation is the point of the capstone: main.c is the
 * program's face, this is its memory, and the header is the
 * agreement between them.
 */

#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "dashboard.h"

/* Not in the header, so this one is private to this file. */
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

void dashboard_clear(Dashboard *board)
{
    board->one_thing[0] = '\0';
    board->task_count = 0;
    board->reading_count = 0;
}

const char *priority_name(int priority)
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

void today_iso(char *buffer, size_t size)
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

/* --- tasks --------------------------------------------------- */

int dashboard_add_task(Dashboard *board, const char *title, int priority)
{
    Task *slot;

    if (board->task_count >= MAX_TASKS) {
        return 0;
    }

    slot = &board->tasks[board->task_count];
    strncpy(slot->title, title, MAX_TITLE - 1);
    slot->title[MAX_TITLE - 1] = '\0';
    slot->priority = priority;
    board->task_count++;
    return 1;
}

int dashboard_remove_task(Dashboard *board, int position)
{
    int i;

    if (position < 1 || position > board->task_count) {
        return 0;
    }

    for (i = position - 1; i < board->task_count - 1; i++) {
        board->tasks[i] = board->tasks[i + 1];
    }

    board->task_count--;
    return 1;
}

void dashboard_sort_tasks(Dashboard *board)
{
    int i;
    int j;
    int best;
    Task temp;

    for (i = 0; i < board->task_count - 1; i++) {
        best = i;

        for (j = i + 1; j < board->task_count; j++) {
            if (board->tasks[j].priority < board->tasks[best].priority) {
                best = j;
            }
        }

        if (best != i) {
            temp = board->tasks[i];
            board->tasks[i] = board->tasks[best];
            board->tasks[best] = temp;
        }
    }
}

int dashboard_urgent_count(const Dashboard *board)
{
    int i;
    int n = 0;

    for (i = 0; i < board->task_count; i++) {
        if (board->tasks[i].priority == 1) {
            n++;
        }
    }

    return n;
}

/* --- readings ------------------------------------------------ */

int dashboard_add_reading(Dashboard *board, const char *day,
                          int energy, int mood)
{
    Reading *slot;

    if (board->reading_count >= MAX_MOODS) {
        return 0;
    }

    slot = &board->readings[board->reading_count];
    strncpy(slot->day, day, DATE_LEN - 1);
    slot->day[DATE_LEN - 1] = '\0';
    slot->energy = energy;
    slot->mood = mood;
    board->reading_count++;
    return 1;
}

double dashboard_average_energy(const Dashboard *board)
{
    int i;
    double total = 0.0;

    if (board->reading_count == 0) {
        return 0.0;
    }

    for (i = 0; i < board->reading_count; i++) {
        total += board->readings[i].energy;
    }

    return total / board->reading_count;
}

double dashboard_average_mood(const Dashboard *board)
{
    int i;
    double total = 0.0;

    if (board->reading_count == 0) {
        return 0.0;
    }

    for (i = 0; i < board->reading_count; i++) {
        total += board->readings[i].mood;
    }

    return total / board->reading_count;
}

/* --- the one file -------------------------------------------- */

/* Every line starts with a word saying what kind of record it is,
 * so one file can hold three different shapes of thing. */
int dashboard_save(const Dashboard *board)
{
    FILE *file = fopen(SAVE_FILE, "w");
    char safe[MAX_TITLE];
    int i;

    if (file == NULL) {
        return 0;
    }

    if (board->one_thing[0] != '\0') {
        strcpy(safe, board->one_thing);
        spaces_to_underscores(safe);
        fprintf(file, "ONETHING %s\n", safe);
    }

    for (i = 0; i < board->task_count; i++) {
        strcpy(safe, board->tasks[i].title);
        spaces_to_underscores(safe);
        fprintf(file, "TASK %d %s\n", board->tasks[i].priority, safe);
    }

    for (i = 0; i < board->reading_count; i++) {
        fprintf(file, "MOOD %s %d %d\n", board->readings[i].day,
                board->readings[i].energy, board->readings[i].mood);
    }

    fclose(file);
    return 1;
}

int dashboard_load(Dashboard *board)
{
    FILE *file = fopen(SAVE_FILE, "r");
    char kind[16];
    char text[MAX_TITLE];
    char day[DATE_LEN];
    int priority;
    int energy;
    int mood;

    if (file == NULL) {
        return 0;
    }

    dashboard_clear(board);

    /* Read the tag first, then read the rest according to it.
     * A line whose tag is unknown, or whose fields do not match,
     * is skipped rather than abandoning the whole file. */
    while (fscanf(file, "%15s", kind) == 1) {
        if (strcmp(kind, "ONETHING") == 0) {
            if (fscanf(file, "%45s", text) == 1) {
                underscores_to_spaces(text);
                strncpy(board->one_thing, text, MAX_ONE_THING - 1);
                board->one_thing[MAX_ONE_THING - 1] = '\0';
            }
        } else if (strcmp(kind, "TASK") == 0) {
            if (fscanf(file, "%d %45s", &priority, text) == 2) {
                underscores_to_spaces(text);
                dashboard_add_task(board, text, priority);
            }
        } else if (strcmp(kind, "MOOD") == 0) {
            if (fscanf(file, "%10s %d %d", day, &energy, &mood) == 3) {
                dashboard_add_reading(board, day, energy, mood);
            }
        }
    }

    fclose(file);
    return 1;
}
