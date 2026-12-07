#include "text_editor.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char *duplicate_string(const char *s)
{
    size_t len;
    char *copy;
    if (!s) s = "";
    len = strlen(s);
    copy = (char *)malloc(len + 1);
    if (copy) memcpy(copy, s, len + 1);
    return copy;
}

Node *create_node(const char *text)
{
    Node *node = (Node *)malloc(sizeof(Node));
    if (!node) return NULL;
    node->text = duplicate_string(text);
    if (!node->text) { free(node); return NULL; }
    node->prev = node->next = NULL;
    return node;
}

void editor_clear_lines(TextEditor *editor)
{
    Node *node, *next;
    if (!editor) return;
    for (node = editor->head; node; node = next) {
        next = node->next;
        free(node->text);
        free(node);
    }
    editor->head = editor->tail = editor->cursor = NULL;
}

void editor_init(TextEditor *editor)
{
    if (!editor) return;
    memset(editor, 0, sizeof(*editor));
    editor->head = editor->tail = editor->cursor = create_node("");
    editor->cursorLine = 1;
    editor->cursorPos = 0;
}

void editor_destroy(TextEditor *editor)
{
    if (!editor) return;
    editor_clear_lines(editor);
    free(editor->clipboard);
    editor->clipboard = NULL;
}

size_t editor_line_length(const Node *node)
{
    return node ? strlen(node->text) : 0;
}

size_t editor_line_count(const TextEditor *editor)
{
    size_t count = 0;
    Node *node;
    if (!editor) return 0;
    for (node = editor->head; node; node = node->next) count++;
    return count;
}

size_t editor_character_count(const TextEditor *editor)
{
    size_t count = 0;
    Node *node;
    if (!editor) return 0;
    for (node = editor->head; node; node = node->next) count += strlen(node->text);
    return count;
}

Node *editor_get_line(TextEditor *editor, int lineNumber)
{
    Node *node;
    int current = 1;
    if (!editor || lineNumber < 1) return NULL;
    for (node = editor->head; node; node = node->next, current++)
        if (current == lineNumber) return node;
    return NULL;
}

void editor_set_cursor(TextEditor *editor, int lineNumber, size_t column)
{
    Node *node;
    if (!editor) return;
    if (lineNumber < 1) lineNumber = 1;
    node = editor_get_line(editor, lineNumber);
    if (!node) {
        node = editor->tail;
        lineNumber = (int)editor_line_count(editor);
    }
    editor->cursor = node;
    editor->cursorLine = lineNumber;
    editor->cursorPos = column > strlen(node->text) ? strlen(node->text) : column;
}

void editor_normalize_cursor(TextEditor *editor)
{
    if (!editor) return;
    if (!editor->head) {
        editor->head = editor->tail = editor->cursor = create_node("");
        editor->cursorLine = 1;
        editor->cursorPos = 0;
        return;
    }
    if (!editor->cursor) editor->cursor = editor->head;
    editor->cursorLine = 1;
    {
        Node *node;
        for (node = editor->head; node && node != editor->cursor; node = node->next)
            editor->cursorLine++;
    }
    if (editor->cursorPos > strlen(editor->cursor->text))
        editor->cursorPos = strlen(editor->cursor->text);
}

int editor_insert_line_after(TextEditor *editor, Node *at, const char *text)
{
    Node *node;
    if (!editor) return 0;
    node = create_node(text);
    if (!node) return 0;
    if (!at) {
        node->next = editor->head;
        if (editor->head) editor->head->prev = node;
        else editor->tail = node;
        editor->head = node;
    } else {
        node->prev = at;
        node->next = at->next;
        if (at->next) at->next->prev = node;
        else editor->tail = node;
        at->next = node;
    }
    if (!editor->cursor) editor->cursor = node;
    return 1;
}

int editor_is_empty(const TextEditor *editor)
{
    return !editor || !editor->head ||
           (editor->head == editor->tail && editor->head->text[0] == '\0');
}

void editor_print(const TextEditor *editor)
{
    Node *node;
    int line = 1;
    if (!editor || !editor->head) { puts("[empty document]"); return; }
    puts("\n--------------- DOCUMENT ---------------");
    for (node = editor->head; node; node = node->next, line++)
        printf("%3d | %s\n", line, node->text);
    puts("----------------------------------------");
    printf("Cursor: line %d, column %zu (columns are 0-based)\n",
           editor->cursorLine, editor->cursorPos);
    printf("Lines: %zu | Characters: %zu\n",
           editor_line_count(editor), editor_character_count(editor));
}
