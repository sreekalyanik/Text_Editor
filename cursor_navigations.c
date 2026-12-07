#include "cursor_navigations.h"
#include <string.h>

void move_cursor_left(TextEditor *e)
{
    if (!e || !e->cursor) return;
    if (e->cursorPos > 0) e->cursorPos--;
    else if (e->cursor->prev) {
        e->cursor = e->cursor->prev;
        e->cursorLine--;
        e->cursorPos = strlen(e->cursor->text);
    }
}
void move_cursor_right(TextEditor *e)
{
    size_t len;
    if (!e || !e->cursor) return;
    len = strlen(e->cursor->text);
    if (e->cursorPos < len) e->cursorPos++;
    else if (e->cursor->next) {
        e->cursor = e->cursor->next;
        e->cursorLine++;
        e->cursorPos = 0;
    }
}
void move_cursor_up(TextEditor *e)
{
    size_t len;
    if (!e || !e->cursor || !e->cursor->prev) return;
    e->cursor = e->cursor->prev;
    e->cursorLine--;
    len = strlen(e->cursor->text);
    if (e->cursorPos > len) e->cursorPos = len;
}
void move_cursor_down(TextEditor *e)
{
    size_t len;
    if (!e || !e->cursor || !e->cursor->next) return;
    e->cursor = e->cursor->next;
    e->cursorLine++;
    len = strlen(e->cursor->text);
    if (e->cursorPos > len) e->cursorPos = len;
}
void move_cursor_home(TextEditor *e) { if (e) e->cursorPos = 0; }
void move_cursor_end(TextEditor *e)
{
    if (e && e->cursor) e->cursorPos = strlen(e->cursor->text);
}
void move_cursor_file_start(TextEditor *e)
{
    if (!e) return;
    e->cursor = e->head;
    e->cursorLine = 1;
    e->cursorPos = 0;
}
void move_cursor_file_end(TextEditor *e)
{
    if (!e) return;
    e->cursor = e->tail;
    e->cursorLine = (int)editor_line_count(e);
    e->cursorPos = strlen(e->tail->text);
}
