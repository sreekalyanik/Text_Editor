#ifndef REDO_UNDO_H
#define REDO_UNDO_H
#include "text_editor.h"

void history_init(History *history);
void history_destroy(History *history);
int history_save_undo(History *history, const TextEditor *editor);
void history_clear_redo(History *history);
int history_undo(History *history, TextEditor *editor);
int history_redo(History *history, TextEditor *editor);

#endif
