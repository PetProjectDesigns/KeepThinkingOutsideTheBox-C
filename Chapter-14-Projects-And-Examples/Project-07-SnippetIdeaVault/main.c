/* Snippet And Idea Vault - Project 07
 *
 * A place to keep things you will want again, findable by any
 * word in them - so you never have to decide in advance what
 * category a thing belongs to.
 *
 * This is the dynamic memory project. Two different allocations
 * happen here, for two different reasons:
 *
 *   - the ARRAY of snippets grows with realloc as you add more
 *   - each snippet's BODY is malloc'd to exactly the length it
 *     needs, because bodies vary from one line to twenty
 *
 * Everything allocated is freed by free_vault before exit.
 */

#define _CRT_SECURE_NO_WARNINGS

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TITLE 40
#define MAX_TAG 10
#define MAX_LINE 200
#define START_CAPACITY 4

typedef struct {
    char title[MAX_TITLE];
    char tag[MAX_TAG];
    char *body;            /* malloc'd - must be freed */
} Snippet;

static Snippet *vault;     /* malloc'd array - must be freed */
static int vault_count;
static int vault_capacity;

static void trim_newline(char *text)
{
    text[strcspn(text, "\r\n")] = '\0';
}

/* Lower-cased comparison, so searching ignores capitals. */
static int contains_ignoring_case(const char *haystack, const char *needle)
{
    char lower_hay[MAX_LINE * 4];
    char lower_needle[MAX_LINE];
    size_t i;

    for (i = 0; haystack[i] != '\0' && i < sizeof lower_hay - 1; i++) {
        lower_hay[i] = (char)tolower((unsigned char)haystack[i]);
    }
    lower_hay[i] = '\0';

    for (i = 0; needle[i] != '\0' && i < sizeof lower_needle - 1; i++) {
        lower_needle[i] = (char)tolower((unsigned char)needle[i]);
    }
    lower_needle[i] = '\0';

    return strstr(lower_hay, lower_needle) != NULL;
}

/* Makes room for one more snippet, doubling the array when it
 * runs out. Returns 0 if the memory could not be had. */
static int ensure_room(void)
{
    Snippet *bigger;
    int wanted;

    if (vault_count < vault_capacity) {
        return 1;
    }

    wanted = vault_capacity == 0 ? START_CAPACITY : vault_capacity * 2;

    /* realloc into a TEMPORARY. If it fails it returns NULL, and
     * assigning that straight to vault would lose the old array
     * for good - a leak and a disaster in one line. */
    bigger = realloc(vault, (size_t)wanted * sizeof(Snippet));

    if (bigger == NULL) {
        printf("  Out of memory - the vault is staying as it is.\n");
        return 0;
    }

    vault = bigger;

    /* realloc leaves the NEW slots full of whatever was in that
     * memory before. Setting each body to NULL means an unused
     * slot holds a pointer that is safe to free - and free(NULL)
     * is defined to do nothing, so nothing has to check. */
    while (vault_capacity < wanted) {
        vault[vault_capacity].body = NULL;
        vault_capacity++;
    }

    return 1;
}

/* Copies text into memory of exactly the right size.
 * Returns NULL if there was none to be had. */
static char *duplicate(const char *text)
{
    size_t size = strlen(text) + 1;   /* +1 for the terminator */
    char *copy = malloc(size);

    if (copy == NULL) {
        return NULL;
    }

    memcpy(copy, text, size);
    return copy;
}

static int add_snippet(const char *title, const char *tag, const char *body)
{
    char *copy;

    if (!ensure_room()) {
        return 0;
    }

    copy = duplicate(body);

    if (copy == NULL) {
        printf("  Out of memory - that snippet was not added.\n");
        return 0;
    }

    strncpy(vault[vault_count].title, title, MAX_TITLE - 1);
    vault[vault_count].title[MAX_TITLE - 1] = '\0';
    strncpy(vault[vault_count].tag, tag, MAX_TAG - 1);
    vault[vault_count].tag[MAX_TAG - 1] = '\0';
    vault[vault_count].body = copy;
    vault_count++;
    return 1;
}

/* Removing frees THAT snippet's body first. Shifting the array
 * down afterwards would otherwise overwrite the pointer and the
 * memory it points at would be lost forever. */
static void remove_snippet(int at)
{
    int i;

    free(vault[at].body);

    for (i = at; i < vault_count - 1; i++) {
        vault[i] = vault[i + 1];
    }

    vault_count--;
}

/* Every malloc in this program has its matching free here. */
static void free_vault(void)
{
    int i;

    for (i = 0; i < vault_count; i++) {
        free(vault[i].body);
    }

    free(vault);
    vault = NULL;
    vault_count = 0;
    vault_capacity = 0;
}

static int matches(const Snippet *item, const char *search)
{
    if (search[0] == '\0') {
        return 1;
    }

    return contains_ignoring_case(item->title, search) ||
           contains_ignoring_case(item->tag, search) ||
           contains_ignoring_case(item->body, search);
}

static void show_vault(const char *search)
{
    int i;
    int shown = 0;

    printf("\n");

    if (vault_count == 0) {
        printf("  The vault is empty. Press A to add something.\n\n");
        return;
    }

    for (i = 0; i < vault_count; i++) {
        if (!matches(&vault[i], search)) {
            continue;
        }

        shown++;
        printf("  %2d. [%s] %s\n", i + 1, vault[i].tag, vault[i].title);
        printf("      %s\n", vault[i].body);
    }

    printf("\n");

    if (search[0] != '\0') {
        printf("  Showing %d of %d, matching \"%s\".\n\n",
               shown, vault_count, search);
    } else {
        printf("  %d %s stored. Room for %d before it grows again.\n\n",
               vault_count, vault_count == 1 ? "snippet" : "snippets",
               vault_capacity - vault_count);
    }
}

static void read_and_add(void)
{
    char title[MAX_LINE];
    char tag[MAX_LINE];
    char body[MAX_LINE];

    printf("  Title: ");

    if (fgets(title, (int)sizeof title, stdin) == NULL) {
        return;
    }

    trim_newline(title);

    if (title[0] == '\0') {
        printf("\n  Nothing typed, nothing added.\n");
        return;
    }

    printf("  Tag (code, idea, link): ");

    if (fgets(tag, (int)sizeof tag, stdin) == NULL) {
        return;
    }

    trim_newline(tag);

    if (tag[0] == '\0') {
        strcpy(tag, "idea");
    }

    printf("  The snippet itself: ");

    if (fgets(body, (int)sizeof body, stdin) == NULL) {
        return;
    }

    trim_newline(body);

    if (add_snippet(title, tag, body)) {
        printf("\n  Stored.\n");
    }
}

static void handle_delete(const char *line)
{
    int number = atoi(line + 1);

    if (number < 1 || number > vault_count) {
        printf("\n  There is no snippet %s.\n", line + 1);
        return;
    }

    printf("\n  Deleted: %s\n", vault[number - 1].title);
    remove_snippet(number - 1);
}

static void print_menu(void)
{
    printf("  A) Add   /word) Search   D2) Delete 2   Q) Quit\n");
    printf("  > ");
}

int main(void)
{
    char line[MAX_LINE];
    char search[MAX_LINE];

    search[0] = '\0';

    add_snippet("Guard clause shape", "code",
                "if (bad) { return; } then carry on assuming good");
    add_snippet("Why I keep this vault", "idea",
                "Because the thought arrives once and leaves fast");

    printf("\n  SNIPPET AND IDEA VAULT\n");
    printf("  Throw it in. Find it by any word in it.\n");

    for (;;) {
        show_vault(search);
        print_menu();

        if (fgets(line, (int)sizeof line, stdin) == NULL) {
            printf("\n  Bye.\n\n");
            free_vault();
            return 0;
        }

        trim_newline(line);

        if (line[0] == 'Q' || line[0] == 'q') {
            printf("\n  Bye.\n\n");
            free_vault();
            return 0;
        } else if (line[0] == '/') {
            strcpy(search, line + 1);
        } else if (line[0] == 'A' || line[0] == 'a') {
            search[0] = '\0';
            read_and_add();
        } else if (line[0] == 'D' || line[0] == 'd') {
            handle_delete(line);
        } else if (line[0] == '\0') {
            search[0] = '\0';
        } else {
            printf("\n  Type A, /word, D with a number, or Q.\n");
        }
    }
}
