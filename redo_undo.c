#include "redo_undo.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

static int stack_push(SnapshotStack *stack, char *snapshot)
{
    if (stack->size == stack->capacity) {
        size_t newCap = stack->capacity ? stack->capacity * 2 : INITIAL_STACK_CAPACITY;
        char **items = (char **)realloc(stack->items, newCap * sizeof(char *));
        if (!items) return 0;
        stack->items = items;
        stack->capacity = newCap;
    }
    stack->items[stack->size++] = snapshot;
    return 1;
}

/* Snapshots use line-based records; escaping preserves backslashes and newlines. */
static char *make_safe_snapshot(const TextEditor *editor)
{
    size_t total = 128, used = 0;
    Node *node;
    char header[96];
    char *out;
    snprintf(header, sizeof(header), "%d %zu\n", editor->cursorLine, editor->cursorPos);
    total += strlen(header);
    for (node = editor->head; node; node = node->next) {
        const unsigned char *p = (const unsigned char *)node->text;
        while (*p) { total += (*p == '\\' || *p == '\n') ? 2 : 1; p++; }
        total += 1;
    }
    out = (char *)malloc(total);
    if (!out) return NULL;
    used = (size_t)sprintf(out, "%s", header);
    for (node = editor->head; node; node = node->next) {
        const unsigned char *p = (const unsigned char *)node->text;
        while (*p) {
            if (*p == '\\') { out[used++] = '\\'; out[used++] = '\\'; }
            else if (*p == '\n') { out[used++] = '\\'; out[used++] = 'n'; }
            else out[used++] = (char)*p;
            p++;
        }
        out[used++] = '\n';
    }
    out[used] = '\0';
    return out;
}

static int restore_snapshot(TextEditor *editor, const char *snapshot)
{
    const char *headerEnd, *p, *end;
    char header[96];
    int cursorLine = 1;
    size_t cursorPos = 0;
    Node *head = NULL, *tail = NULL;
    if (!snapshot) return 0;
    headerEnd = strchr(snapshot, '\n');
    if (!headerEnd) return 0;
    {
        size_t hlen = (size_t)(headerEnd - snapshot);
        if (hlen >= sizeof(header)) return 0;
        memcpy(header, snapshot, hlen);
        header[hlen] = '\0';
        if (sscanf(header, "%d %zu", &cursorLine, &cursorPos) != 2) return 0;
    }
    p = headerEnd + 1;
    end = snapshot + strlen(snapshot);
    while (p < end) {
        const char *lineEnd = memchr(p, '\n', (size_t)(end - p));
        size_t len, i, w = 0;
        char *decoded;
        Node *node;
        if (!lineEnd) lineEnd = end;
        len = (size_t)(lineEnd - p);
        decoded = (char *)malloc(len + 1);
        if (!decoded) goto fail;
        for (i = 0; i < len; i++) {
            if (p[i] == '\\' && i + 1 < len) {
                i++;
                decoded[w++] = (p[i] == 'n') ? '\n' : p[i];
            } else {
                decoded[w++] = p[i];
            }
        }
        decoded[w] = '\0';
        node = create_node(decoded);
        free(decoded);
        if (!node) goto fail;
        node->prev = tail;
        if (tail) tail->next = node;
        else head = node;
        tail = node;
        p = (lineEnd < end) ? lineEnd + 1 : end;
    }
    if (!head) {
        head = tail = create_node("");
        if (!head) goto fail;
    }
    editor_clear_lines(editor);
    editor->head = head;
    editor->tail = tail;
    editor_set_cursor(editor, cursorLine, cursorPos);
    free(editor->clipboard);
    editor->clipboard = NULL;
    return 1;
fail:
    while (head) {
        Node *next = head->next;
        free(head->text);
        free(head);
        head = next;
    }
    return 0;
}

void history_init(History *history)
{
    memset(history, 0, sizeof(*history));
}
void history_destroy(History *history)
{
    size_t i;
    if (!history) return;
    for (i = 0; i < history->undoStack.size; i++) free(history->undoStack.items[i]);
    for (i = 0; i < history->redoStack.size; i++) free(history->redoStack.items[i]);
    free(history->undoStack.items);
    free(history->redoStack.items);
    memset(history, 0, sizeof(*history));
}
int history_save_undo(History *history, const TextEditor *editor)
{
    char *snapshot = make_safe_snapshot(editor);
    if (!snapshot) return 0;
    if (!stack_push(&history->undoStack, snapshot)) { free(snapshot); return 0; }
    return 1;
}
void history_clear_redo(History *history)
{
    size_t i;
    for (i = 0; i < history->redoStack.size; i++) free(history->redoStack.items[i]);
    history->redoStack.size = 0;
}
int history_undo(History *history, TextEditor *editor)
{
    char *current;
    if (!history || !editor || history->undoStack.size == 0) return 0;
    current = make_safe_snapshot(editor);
    if (!current) return 0;
    if (!stack_push(&history->redoStack, current)) { free(current); return 0; }
    return restore_snapshot(editor, history->undoStack.items[--history->undoStack.size]);
}
int history_redo(History *history, TextEditor *editor)
{
    char *current;
    if (!history || !editor || history->redoStack.size == 0) return 0;
    current = make_safe_snapshot(editor);
    if (!current) return 0;
    if (!stack_push(&history->undoStack, current)) { free(current); return 0; }
    return restore_snapshot(editor, history->redoStack.items[--history->redoStack.size]);
}
