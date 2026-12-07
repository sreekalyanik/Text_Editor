#ifndef TEXT_OPS_H
#define TEXT_OPS_H
#include "text_editor.h"

int insert_text(TextEditor *editor, const char *text);
int split_line(TextEditor *editor);
int delete_characters(TextEditor *editor, size_t count);
int delete_current_line(TextEditor *editor);
int copy_line(TextEditor *editor);
int cut_line(TextEditor *editor);
int paste_text(TextEditor *editor);

#endif
