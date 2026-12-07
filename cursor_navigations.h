#ifndef CURSOR_NAVIGATIONS_H
#define CURSOR_NAVIGATIONS_H
#include "text_editor.h"

void move_cursor_left(TextEditor *editor);
void move_cursor_right(TextEditor *editor);
void move_cursor_up(TextEditor *editor);
void move_cursor_down(TextEditor *editor);
void move_cursor_home(TextEditor *editor);
void move_cursor_end(TextEditor *editor);
void move_cursor_file_start(TextEditor *editor);
void move_cursor_file_end(TextEditor *editor);

#endif
