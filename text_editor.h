#ifndef TEXT_EDITOR_H
#define TEXT_EDITOR_H

#include <stddef.h>

#define INITIAL_STACK_CAPACITY 8
#define MAX_COMMAND_LENGTH 4096

typedef struct Node {
    char *text;
    struct Node *prev;
    struct Node *next;
} Node;

typedef struct {
    Node *head;
    Node *tail;
    Node *cursor;
    int cursorLine;       /* 1-based */
    size_t cursorPos;     /* 0-based */
    char *clipboard;
    char currentFile[512];
} TextEditor;

typedef struct {
    char **items;
    size_t size;
    size_t capacity;
} SnapshotStack;

typedef struct {
    SnapshotStack undoStack;
    SnapshotStack redoStack;
} History;

char *duplicate_string(const char *s);
void editor_init(TextEditor *editor);
void editor_destroy(TextEditor *editor);
Node *create_node(const char *text);
void editor_clear_lines(TextEditor *editor);
size_t editor_line_length(const Node *node);
size_t editor_line_count(const TextEditor *editor);
size_t editor_character_count(const TextEditor *editor);
Node *editor_get_line(TextEditor *editor, int lineNumber);
void editor_set_cursor(TextEditor *editor, int lineNumber, size_t column);
void editor_normalize_cursor(TextEditor *editor);
int editor_insert_line_after(TextEditor *editor, Node *at, const char *text);
void editor_print(const TextEditor *editor);
int editor_is_empty(const TextEditor *editor);

#endif
