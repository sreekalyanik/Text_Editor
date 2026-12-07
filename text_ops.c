#include "text_ops.h"
#include <stdlib.h>
#include <string.h>

int insert_text(TextEditor *editor, const char *text)
{
    size_t oldLen, addLen;
    char *updated;
    if (!editor || !editor->cursor || !text) return 0;
    oldLen = strlen(editor->cursor->text);
    addLen = strlen(text);
    if (editor->cursorPos > oldLen) editor->cursorPos = oldLen;
    updated = (char *)malloc(oldLen + addLen + 1);
    if (!updated) return 0;
    memcpy(updated, editor->cursor->text, editor->cursorPos);
    memcpy(updated + editor->cursorPos, text, addLen);
    memcpy(updated + editor->cursorPos + addLen,
           editor->cursor->text + editor->cursorPos,
           oldLen - editor->cursorPos + 1);
    free(editor->cursor->text);
    editor->cursor->text = updated;
    editor->cursorPos += addLen;
    return 1;
}

int split_line(TextEditor *editor)
{
    Node *current, *newNode;
    char *left, *right;
    size_t len;
    if (!editor || !editor->cursor) return 0;
    current = editor->cursor;
    len = strlen(current->text);
    if (editor->cursorPos > len) editor->cursorPos = len;
    left = (char *)malloc(editor->cursorPos + 1);
    right = duplicate_string(current->text + editor->cursorPos);
    if (!left || !right) { free(left); free(right); return 0; }
    memcpy(left, current->text, editor->cursorPos);
    left[editor->cursorPos] = '\0';
    newNode = create_node(right);
    free(right);
    if (!newNode) { free(left); return 0; }

    free(current->text);
    current->text = left;
    newNode->prev = current;
    newNode->next = current->next;
    if (current->next) current->next->prev = newNode;
    else editor->tail = newNode;
    current->next = newNode;
    editor->cursor = newNode;
    editor->cursorLine++;
    editor->cursorPos = 0;
    return 1;
}

int delete_characters(TextEditor *editor, size_t count)
{
    size_t len, available, removeCount;
    char *line;
    if (!editor || !editor->cursor) return 0;
    line = editor->cursor->text;
    len = strlen(line);
    if (editor->cursorPos > len) editor->cursorPos = len;
    available = len - editor->cursorPos;
    removeCount = count < available ? count : available;
    if (!removeCount) return 0;
    memmove(line + editor->cursorPos, line + editor->cursorPos + removeCount,
            len - editor->cursorPos - removeCount + 1);
    return 1;
}

int delete_current_line(TextEditor *editor)
{
    Node *victim, *next;
    if (!editor || !editor->cursor) return 0;
    victim = editor->cursor;
    if (victim->prev) victim->prev->next = victim->next;
    else editor->head = victim->next;
    if (victim->next) victim->next->prev = victim->prev;
    else editor->tail = victim->prev;

    next = victim->next ? victim->next : victim->prev;
    free(victim->text);
    free(victim);
    if (!editor->head) {
        editor->head = editor->tail = create_node("");
        if (!editor->head) { editor->cursor = NULL; return 0; }
        editor->cursor = editor->head;
        editor->cursorLine = 1;
        editor->cursorPos = 0;
    } else {
        editor->cursor = next;
        editor->cursorLine = 1;
        {
            Node *n;
            for (n = editor->head; n && n != next; n = n->next) editor->cursorLine++;
        }
        if (editor->cursorPos > strlen(next->text)) editor->cursorPos = strlen(next->text);
    }
    return 1;
}

int copy_line(TextEditor *editor)
{
    char *copy;
    if (!editor || !editor->cursor) return 0;
    copy = duplicate_string(editor->cursor->text);
    if (!copy) return 0;
    free(editor->clipboard);
    editor->clipboard = copy;
    return 1;
}

int cut_line(TextEditor *editor)
{
    if (!copy_line(editor)) return 0;
    return delete_current_line(editor);
}

int paste_text(TextEditor *editor)
{
    if (!editor || !editor->clipboard) return 0;
    return insert_text(editor, editor->clipboard);
}
