/* Idea Web - Bonus Project 07
 *
 * A list you can insert into anywhere without shuffling anything,
 * because the items are not in slots - each one simply knows
 * which one comes next.
 *
 * Compare Bonus Project 03, where deleting from the middle of an array
 * meant copying every item after it down one place. Here, removing
 * an item is a matter of pointing the one before it somewhere else.
 */

#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TEXT 60
#define MAX_LINE 100

/* A node holds its own text and the address of the next node.
 * The last node's next is NULL, which is how the end is known. */
typedef struct Node {
    char text[MAX_TEXT];
    struct Node *next;
} Node;

/* The whole list is one pointer: the first node, or NULL. */
static Node *head;

static void trim_newline(char *text)
{
    text[strcspn(text, "\r\n")] = '\0';
}

static int list_length(void)
{
    Node *walk = head;
    int n = 0;

    while (walk != NULL) {
        n++;
        walk = walk->next;
    }

    return n;
}

/* Returns the node at a position counting from 1, or NULL. */
static Node *node_at(int position)
{
    Node *walk = head;
    int n = 1;

    while (walk != NULL && n < position) {
        walk = walk->next;
        n++;
    }

    return walk;
}

/* Builds one node. Returns NULL if there was no memory. */
static Node *make_node(const char *text)
{
    Node *node = malloc(sizeof(Node));

    if (node == NULL) {
        return NULL;
    }

    strncpy(node->text, text, MAX_TEXT - 1);
    node->text[MAX_TEXT - 1] = '\0';
    node->next = NULL;
    return node;
}

static void add_to_end(const char *text)
{
    Node *node = make_node(text);
    Node *walk;

    if (node == NULL) {
        printf("\n  Out of memory - nothing added.\n");
        return;
    }

    if (head == NULL) {
        head = node;
        return;
    }

    walk = head;

    while (walk->next != NULL) {
        walk = walk->next;
    }

    walk->next = node;
}

/* Inserts so the new node ends up AT that position.
 * Nothing else moves - only one pointer changes. */
static void insert_at(int position, const char *text)
{
    Node *node;
    Node *before;

    if (position < 1 || position > list_length() + 1) {
        printf("\n  Position must be between 1 and %d.\n", list_length() + 1);
        return;
    }

    node = make_node(text);

    if (node == NULL) {
        printf("\n  Out of memory - nothing inserted.\n");
        return;
    }

    if (position == 1) {
        node->next = head;
        head = node;
        return;
    }

    before = node_at(position - 1);
    node->next = before->next;
    before->next = node;
}

/* Removing is two pointer moves and a free. No shifting at all,
 * however long the list is. */
static void remove_at(int position)
{
    Node *before;
    Node *doomed;

    if (position < 1 || position > list_length()) {
        printf("\n  There is no idea %d.\n", position);
        return;
    }

    if (position == 1) {
        doomed = head;
        head = head->next;
    } else {
        before = node_at(position - 1);
        doomed = before->next;
        before->next = doomed->next;
    }

    printf("\n  Removed: %s\n", doomed->text);
    free(doomed);
}

/* Every node was malloc'd, so every node must be freed. Note the
 * next pointer is saved BEFORE the free - reading doomed->next
 * afterwards would be reading memory you have given back. */
static void free_all(void)
{
    Node *walk = head;
    Node *next;

    while (walk != NULL) {
        next = walk->next;
        free(walk);
        walk = next;
    }

    head = NULL;
}

static void show_web(void)
{
    Node *walk = head;
    int n = 1;

    printf("\n");

    if (head == NULL) {
        printf("  The web is empty. Type an idea to start it.\n\n");
        return;
    }

    while (walk != NULL) {
        printf("  %2d. %s\n", n, walk->text);
        walk = walk->next;
        n++;
    }

    printf("\n  %d %s linked.\n\n", n - 1, n - 1 == 1 ? "idea" : "ideas");
}

static void handle_insert(const char *line)
{
    char text[MAX_LINE];
    int position = atoi(line + 1);

    if (position < 1) {
        printf("\n  Use I2 to insert before idea 2.\n");
        return;
    }

    printf("  The new idea: ");

    if (fgets(text, (int)sizeof text, stdin) == NULL) {
        return;
    }

    trim_newline(text);

    if (text[0] == '\0') {
        printf("\n  Nothing typed, nothing inserted.\n");
        return;
    }

    insert_at(position, text);
}

static void print_menu(void)
{
    printf("  Type an idea to add it to the end.\n");
    printf("  I2) Insert before 2   D2) Delete 2   Q) Quit\n");
    printf("  > ");
}

int main(void)
{
    char line[MAX_LINE];

    add_to_end("The thing I keep not starting");
    add_to_end("Why that might be");
    add_to_end("The smallest possible first step");

    printf("\n  IDEA WEB\n");
    printf("  Ideas in an order you can change without retyping.\n");

    for (;;) {
        show_web();
        print_menu();

        if (fgets(line, (int)sizeof line, stdin) == NULL) {
            printf("\n  Bye.\n\n");
            free_all();
            return 0;
        }

        trim_newline(line);

        if (line[0] == 'Q' || line[0] == 'q') {
            printf("\n  Bye.\n\n");
            free_all();
            return 0;
        } else if (line[0] == 'I' || line[0] == 'i') {
            handle_insert(line);
        } else if (line[0] == 'D' || line[0] == 'd') {
            remove_at(atoi(line + 1));
        } else if (line[0] == '\0') {
            printf("\n  Nothing typed, nothing added.\n");
        } else {
            add_to_end(line);
        }
    }
}
