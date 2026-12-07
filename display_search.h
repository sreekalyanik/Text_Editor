#ifndef DISPLAY_SEARCH_H
#define DISPLAY_SEARCH_H
#include "text_editor.h"

size_t find_text(const TextEditor *editor, const char *needle);
size_t replace_text(TextEditor *editor, const char *oldText, const char *newText);

#endif
