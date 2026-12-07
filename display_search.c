#include "display_search.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

size_t find_text(const TextEditor *editor, const char *needle)
{
    Node *node;
    size_t count = 0;
    int lineNo = 1;
    if (!editor || !needle || !*needle) return 0;
    for (node = editor->head; node; node = node->next, lineNo++) {
        const char *p = node->text;
        while ((p = strstr(p, needle)) != NULL) {
            count++;
            printf("Found at line %d, column %zu\n",
                   lineNo, (size_t)(p - node->text));
            p++;
        }
    }
    return count;
}

size_t replace_text(TextEditor *editor, const char *oldText, const char *newText)
{
    Node *node;
    size_t replaced = 0, oldLen, newLen;
    if (!editor || !oldText || !*oldText || !newText) return 0;
    oldLen = strlen(oldText);
    newLen = strlen(newText);
    for (node = editor->head; node; node = node->next) {
        char *p = node->text;
        size_t count = 0, oldSize = strlen(node->text), newSize;
        while ((p = strstr(p, oldText)) != NULL) { count++; p += oldLen; }
        if (!count) continue;
        if (newLen >= oldLen) {
            size_t extra = count * (newLen - oldLen);
            char *grown = (char *)realloc(node->text, oldSize + extra + 1);
            if (!grown) continue;
            node->text = grown;
            p = node->text + oldSize;
            *p = '\0';
            while (p >= node->text) {
                char *match = NULL;
                char *scan = node->text;
                while (scan < p) {
                    char *found = strstr(scan, oldText);
                    if (!found || found >= p) break;
                    match = found;
                    scan = found + oldLen;
                }
                if (!match) break;
                {
                    size_t tailLen = strlen(match + oldLen);
                    memmove(match + newLen, match + oldLen, tailLen + 1);
                    memcpy(match, newText, newLen);
                    p = match;
                }
            }
        } else {
            p = node->text;
            while ((p = strstr(p, oldText)) != NULL) {
                memmove(p + newLen, p + oldLen, strlen(p + oldLen) + 1);
                memcpy(p, newText, newLen);
                p += newLen;
            }
        }
        newSize = strlen(node->text);
        (void)newSize;
        replaced += count;
    }
    editor_normalize_cursor(editor);
    return replaced;
}
