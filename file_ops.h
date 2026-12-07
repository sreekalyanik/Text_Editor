#ifndef FILE_OPS_H
#define FILE_OPS_H
#include "text_editor.h"

int open_file(TextEditor *editor, const char *filename);
int save_file(TextEditor *editor, const char *filename);
void close_file(TextEditor *editor);

#endif
