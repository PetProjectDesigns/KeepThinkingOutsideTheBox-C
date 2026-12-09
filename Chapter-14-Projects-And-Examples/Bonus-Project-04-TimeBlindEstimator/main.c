/* Time-Blind Estimator - Bonus Project 04
 *
 * You are not bad at estimating time. You are consistently wrong
 * by roughly the same amount, which is a number you can measure
 * and then multiply by.
 *
 * This is the pointer project. Functions here are handed the
 * ADDRESS of a struct so they can change the caller's own copy.
 */

#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_JOBS 40
#define MAX_NAME 34
#define MAX_LINE 100

typedef struct {
    char name[MAX_NAME];
    int guess;
    int actual;
} Job;

static Job jobs[MAX_JOBS];
static int job_count;

static void trim_newline(char *text)
{
    text[strcspn(text, "\r\n")] = '\0';
}

/* Takes a POINTER, so it fills in the caller's Job rather than a
 * private copy that would vanish when the function returns. */
static void set_job(Job *job, const char *name, int guess, int actual)
{
    strncpy(job->name, name, MAX_NAME - 1);
    job->name[MAX_NAME - 1] = '\0';
    job->guess = guess;
    job->actual = actual;
}

/* Takes a pointer to something it promises not to change, which is
 * what const says here. */
static double job_factor(const Job *job)
{
    if (job->guess == 0) {
        return 0.0;
    }

    /* One side must be a double or C would divide two ints and
     * throw away everything after the decimal point. */
    return (double)job->actual / job->guess;
}

static void add_job(const char *name, int guess, int actual)
{
    if (job_count >= MAX_JOBS) {
        printf("\n  The history is full at %d jobs.\n", MAX_JOBS);
        return;
    }

    /* &jobs[job_count] is "the address of that slot", which is
     * exactly what set_job wants. */
    set_job(&jobs[job_count], name, guess, actual);
    job_count++;
}

static void remove_job(int at)
{
    int i;

    for (i = at; i < job_count - 1; i++) {
        jobs[i] = jobs[i + 1];
    }

    job_count--;
}

/* Your personal multiplier: the average of every job's factor. */
static double personal_factor(void)
{
    int i;
    double total = 0.0;

    if (job_count == 0) {
        return 1.0;
    }

    for (i = 0; i < job_count; i++) {
        total += job_factor(&jobs[i]);
    }

    return total / job_count;
}

static void show_jobs(void)
{
    int i;

    printf("\n");

    if (job_count == 0) {
        printf("  No history yet. Record a job you have finished.\n\n");
        return;
    }

    for (i = 0; i < job_count; i++) {
        printf("  %2d. %-*s  guessed %3d, took %3d   x%.1f\n",
               i + 1, MAX_NAME - 1, jobs[i].name,
               jobs[i].guess, jobs[i].actual, job_factor(&jobs[i]));
    }

    printf("\n");
}

static void show_factor(void)
{
    if (job_count == 0) {
        return;
    }

    printf("  Across %d jobs, things take you about %.2f times your guess.\n\n",
           job_count, personal_factor());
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
    int guess;
    int actual;

    printf("  What was the job? ");

    if (fgets(line, (int)sizeof line, stdin) == NULL) {
        return;
    }

    trim_newline(line);

    if (line[0] == '\0') {
        printf("\n  Nothing typed, nothing recorded.\n");
        return;
    }

    guess = ask_number("You guessed (minutes)", 1, 1440, 30);
    actual = ask_number("It really took (minutes)", 1, 1440, 45);

    add_job(line, guess, actual);
}

static void plan_next(void)
{
    int guess = ask_number("If you think the next job is", 1, 1440, 60);
    double realistic = guess * personal_factor();

    printf("\n  ...budget %d minutes for it.\n", (int)(realistic + 0.5));
}

static void handle_remove(const char *line)
{
    int number = atoi(line + 1);

    if (number < 1 || number > job_count) {
        printf("\n  There is no job %s.\n", line + 1);
        return;
    }

    remove_job(number - 1);
    printf("\n  Removed.\n");
}

static void print_menu(void)
{
    printf("  A) Add a finished job   P) Plan the next one\n");
    printf("  R2) Remove job 2        Q) Quit\n");
    printf("  > ");
}

int main(void)
{
    char line[MAX_LINE];

    add_job("Answer three emails", 15, 40);
    add_job("Tidy the desk", 10, 25);
    add_job("Write the report", 60, 105);

    printf("\n  TIME-BLIND ESTIMATOR\n");
    printf("  You are not bad at time. You are consistent about it.\n");

    for (;;) {
        show_jobs();
        show_factor();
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
        } else if (line[0] == 'P' || line[0] == 'p') {
            plan_next();
        } else if (line[0] == 'R' || line[0] == 'r') {
            handle_remove(line);
        } else {
            printf("\n  Type A, P, R followed by a number, or Q.\n");
        }
    }
}
