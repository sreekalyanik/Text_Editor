#include "file_ops.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int open_file(TextEditor *editor, const char *filename)
{
    FILE *fp;
    char *line = NULL;
    size_t cap = 0;
    long length;
    int ch;
    Node *newHead = NULL, *newTail = NULL;
    if (!editor || !filename || !*filename) return 0;
    fp = fopen(filename, "rb");
    if (!fp) return 0;

    while (1) {
        size_t used = 0;
        char *buffer;
        cap = 128;
        buffer = (char *)malloc(cap);
        if (!buffer) { fclose(fp); goto fail; }
        while ((ch = fgetc(fp)) != EOF && ch != '\n') {
            if (used + 1 >= cap) {
                char *grown;
                cap *= 2;
                grown = (char *)realloc(buffer, cap);
                if (!grown) { free(buffer); fclose(fp); goto fail; }
                buffer = grown;
            }
            if (ch != '\r') buffer[used++] = (char)ch;
        }
        buffer[used] = '\0';
        {
            Node *node = create_node(buffer);
            free(buffer);
            if (!node) { fclose(fp); goto fail; }
            node->prev = newTail;
            if (newTail) newTail->next = node;
            else newHead = node;
            newTail = node;
        }
        if (ch == EOF) break;
    }
    fclose(fp);

    editor_clear_lines(editor);
    editor->head = newHead;
    editor->tail = newTail;
    editor->cursor = newHead;
    editor->cursorLine = 1;
    editor->cursorPos = 0;
    strncpy(editor->currentFile, filename, sizeof(editor->currentFile) - 1);
    editor->currentFile[sizeof(editor->currentFile) - 1] = '\0';
    free(line);
    (void)length;
    return 1;

fail:
    while (newHead) {
        Node *next = newHead->next;
        free(newHead->text);
        free(newHead);
        newHead = next;
    }
    return 0;
}

int save_file(TextEditor *editor, const char *filename)
{
    const char *path = filename;
    FILE *fp;
    Node *node;
    if (!editor) return 0;
    if (!path || !*path) path = editor->currentFile;
    if (!path || !*path) return 0;
    fp = fopen(path, "wb");
    if (!fp) return 0;
    for (node = editor->head; node; node = node->next) {
        if (fputs(node->text, fp) == EOF) { fclose(fp); return 0; }
        if (node->next && fputc('\n', fp) == EOF) { fclose(fp); return 0; }
    }
    if (fclose(fp) != 0) return 0;
    strncpy(editor->currentFile, path, sizeof(editor->currentFile) - 1);
    editor->currentFile[sizeof(editor->currentFile) - 1] = '\0';
    return 1;
}

void close_file(TextEditor *editor)
{
    if (!editor) return;
    editor_clear_lines(editor);
    editor->head = editor->tail = editor->cursor = create_node("");
    editor->cursorLine = 1;
    editor->cursorPos = 0;
    editor->currentFile[0] = '\0';
}
