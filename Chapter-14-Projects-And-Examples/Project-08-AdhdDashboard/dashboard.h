/* dashboard.h - Project 08
 *
 * The HEADER. It says what exists, not how any of it works.
 * Both dashboard.c and main.c include this, so both agree on the
 * types and on what functions they can call.
 */

/* The include guard. The first time this file is read, DASHBOARD_H
 * is not defined, so everything below is used and the name gets
 * defined. Any later #include of this file finds it already
 * defined and skips straight to the #endif - which is what stops
 * the types being declared twice. */
#ifndef DASHBOARD_H
#define DASHBOARD_H

#define MAX_TASKS 40
#define MAX_MOODS 200
#define MAX_TITLE 46
#define MAX_ONE_THING 60
#define DATE_LEN 11
#define SAVE_FILE "adhd-dashboard.txt"

typedef struct {
    char title[MAX_TITLE];
    int priority;              /* 1 = NOW, 2 = SOON, 3 = SOMEDAY */
} Task;

typedef struct {
    char day[DATE_LEN];
    int energy;
    int mood;
} Reading;

/* Everything the dashboard knows, in one place. main.c owns one
 * of these and passes its address to every function below. */
typedef struct {
    char one_thing[MAX_ONE_THING];
    Task tasks[MAX_TASKS];
    int task_count;
    Reading readings[MAX_MOODS];
    int reading_count;
} Dashboard;

/* --- what dashboard.c provides ------------------------------- */

void dashboard_clear(Dashboard *board);

const char *priority_name(int priority);

int dashboard_add_task(Dashboard *board, const char *title, int priority);
int dashboard_remove_task(Dashboard *board, int position);
void dashboard_sort_tasks(Dashboard *board);
int dashboard_urgent_count(const Dashboard *board);

int dashboard_add_reading(Dashboard *board, const char *day,
                          int energy, int mood);
double dashboard_average_energy(const Dashboard *board);
double dashboard_average_mood(const Dashboard *board);

int dashboard_save(const Dashboard *board);
int dashboard_load(Dashboard *board);

void today_iso(char *buffer, size_t size);

#endif /* DASHBOARD_H */
