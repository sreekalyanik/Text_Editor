# Text Editor in C

Console-based text editor implemented in C99. It stores each line in a doubly linked list and keeps undo/redo snapshots in dynamically growing stacks.

## Features

- Insert text at the cursor and split lines
- Delete characters and delete a line
- Left/right/up/down, home/end, top/bottom cursor navigation
- Copy/cut/paste the current line or clipboard text
- Open, save, and close documents
- Search and replace text within lines
- Multi-level undo and redo
- Dynamic allocation and cleanup

## Build on Windows (VS Code + GCC)

Open the integrated terminal in this folder and run:

```powershell
gcc -std=c99 -Wall -Wextra -pedantic text_editor.c editor_core.c text_ops.c file_ops.c cursor_navigations.c display_search.c redo_undo.c -o text_editor.exe
.\text_editor.exe
```

If `make` is installed, you can also run `make` in a compatible shell. On Windows PowerShell, `make` may not be installed by default.

## Build on Linux

```sh
make
./text_editor
```

## Commands

```text
help
insert Hello world
newline
delete 5
delline
left / right / up / down
home / end / top / bottom
copy / cut / paste
find world
replace world|C
open input.txt
save output.txt
save
close
undo / redo
print
exit
```

`insert` inserts text at the current cursor position. Use `newline` to split the current line. `delete n` removes up to `n` characters from the cursor to the end of the current line. `copy` and `cut` operate on the current line; `paste` inserts clipboard text at the cursor.

## Notes and limitations

- This is a learning project, not a full-screen terminal editor like Vim.
- Search and replace operate within individual lines; they do not match across line breaks.
- Undo/redo snapshots preserve document text and cursor position. Clipboard contents and current filename are not part of history.
- For best results, save before using `close`, which clears the in-memory document.
