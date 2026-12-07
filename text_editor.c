#include "text_editor.h"
#include "text_ops.h"
#include "cursor_navigations.h"
#include "file_ops.h"
#include "display_search.h"
#include "redo_undo.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

static void print_help(void)
{
    puts("\nCommands:");
    puts("  insert <text>       Insert text at the cursor");
    puts("  newline             Split the current line at the cursor");
    puts("  delete <n>          Delete up to n characters from the cursor");
    puts("  delline             Delete the current line");
    puts("  left/right/up/down  Move the cursor");
    puts("  home/end            Move to start/end of current line");
    puts("  top/bottom           Move to start/end of the file");
    puts("  copy/cut/paste      Copy, cut, or paste the current line/text");
    puts("  find <text>         Search for text");
    puts("  replace <old>|<new> Replace all occurrences");
    puts("  print               Display all lines and cursor position");
    puts("  open <file>         Open a text file");
    puts("  save [file]         Save to current or specified file");
    puts("  close               Clear the current document");
    puts("  undo / redo         Undo or redo an editing operation");
    puts("  help                Show this help");
    puts("  exit                Exit the editor");
    puts("\nTip: use quotes only as ordinary text; commands are case-sensitive.");
}

static char *trim_left(char *s)
{
    while (*s && isspace((unsigned char)*s)) s++;
    return s;
}


int main(void)
{
    TextEditor editor;
    History history;
    char input[MAX_COMMAND_LENGTH];

    editor_init(&editor);
    history_init(&history);

    puts("==================================");
    puts("       TEXT EDITOR v1.0");
    puts("==================================");
    puts("Type 'help' to see available commands.");
    editor_print(&editor);

    for (;;) {
        char *command, *argument;
        printf("\ntext-editor> ");
        fflush(stdout);

        if (!fgets(input, sizeof(input), stdin)) break;
        input[strcspn(input, "\r\n")] = '\0';
        command = trim_left(input);
        if (*command == '\0') continue;

        argument = command;
        while (*argument && !isspace((unsigned char)*argument)) argument++;
        if (*argument) {
            *argument++ = '\0';
            argument = trim_left(argument);
        } else {
            argument = (char *)"";
        }

        if (strcmp(command, "exit") == 0 || strcmp(command, "quit") == 0) {
            break;
        } else if (strcmp(command, "help") == 0) {
            print_help();
        } else if (strcmp(command, "print") == 0) {
            editor_print(&editor);
        } else if (strcmp(command, "insert") == 0) {
            if (!*argument) {
                puts("Usage: insert <text>");
                continue;
            }
            if (history_save_undo(&history, &editor)) {
                if (insert_text(&editor, argument)) {
                    history_clear_redo(&history);
                    puts("Text inserted.");
                } else {
                    history_undo(&history, &editor);
                    puts("Insert failed (possibly out of memory).");
                }
            } else puts("Could not create undo snapshot.");
        } else if (strcmp(command, "newline") == 0) {
            if (history_save_undo(&history, &editor)) {
                if (split_line(&editor)) {
                    history_clear_redo(&history);
                    puts("Line split.");
                } else { history_undo(&history, &editor); puts("Could not split line."); }
            } else puts("Could not create undo snapshot.");
        } else if (strcmp(command, "delete") == 0) {
            char *end;
            unsigned long n = strtoul(argument, &end, 10);
            if (!*argument || *trim_left(end) || n == 0) {
                puts("Usage: delete <positive_number>");
                continue;
            }
            if (history_save_undo(&history, &editor)) {
                if (delete_characters(&editor, (size_t)n)) {
                    history_clear_redo(&history);
                    puts("Characters deleted.");
                } else { history_undo(&history, &editor); puts("Nothing deleted."); }
            } else puts("Could not create undo snapshot.");
        } else if (strcmp(command, "delline") == 0) {
            if (history_save_undo(&history, &editor)) {
                if (delete_current_line(&editor)) {
                    history_clear_redo(&history);
                    puts("Line deleted.");
                } else { history_undo(&history, &editor); puts("Could not delete line."); }
            } else puts("Could not create undo snapshot.");
        } else if (strcmp(command, "left") == 0) move_cursor_left(&editor);
        else if (strcmp(command, "right") == 0) move_cursor_right(&editor);
        else if (strcmp(command, "up") == 0) move_cursor_up(&editor);
        else if (strcmp(command, "down") == 0) move_cursor_down(&editor);
        else if (strcmp(command, "home") == 0) move_cursor_home(&editor);
        else if (strcmp(command, "end") == 0) move_cursor_end(&editor);
        else if (strcmp(command, "top") == 0) move_cursor_file_start(&editor);
        else if (strcmp(command, "bottom") == 0) move_cursor_file_end(&editor);
        else if (strcmp(command, "copy") == 0) {
            if (copy_line(&editor)) puts("Current line copied.");
            else puts("Copy failed.");
        } else if (strcmp(command, "cut") == 0) {
            if (history_save_undo(&history, &editor)) {
                if (cut_line(&editor)) {
                    history_clear_redo(&history);
                    puts("Current line cut to clipboard.");
                } else { history_undo(&history, &editor); puts("Cut failed."); }
            } else puts("Could not create undo snapshot.");
        } else if (strcmp(command, "paste") == 0) {
            if (history_save_undo(&history, &editor)) {
                if (paste_text(&editor)) {
                    history_clear_redo(&history);
                    puts("Clipboard pasted.");
                } else { history_undo(&history, &editor); puts("Clipboard is empty or paste failed."); }
            } else puts("Could not create undo snapshot.");
        } else if (strcmp(command, "find") == 0) {
            if (!*argument) puts("Usage: find <text>");
            else {
                size_t matches = find_text(&editor, argument);
                printf("Search complete: %zu match(es).\n", matches);
            }
        } else if (strcmp(command, "replace") == 0) {
            char *separator = strchr(argument, '|');
            if (!separator) {
                puts("Usage: replace <old text>|<new text>");
                continue;
            }
            *separator++ = '\0';
            if (!*argument) {
                puts("Old text cannot be empty.");
                continue;
            }
            if (history_save_undo(&history, &editor)) {
                size_t changed = replace_text(&editor, argument, separator);
                if (changed) {
                    history_clear_redo(&history);
                    printf("Replaced %zu occurrence(s).\n", changed);
                } else {
                    puts("No matches found.");
                    /* Avoid keeping an unnecessary history entry. */
                    history_undo(&history, &editor);
                }
            }
        } else if (strcmp(command, "open") == 0) {
            if (!*argument) {
                puts("Usage: open <filename>");
                continue;
            }
            if (history_save_undo(&history, &editor) && open_file(&editor, argument)) {
                history_clear_redo(&history);
                printf("Opened '%s'.\n", argument);
            } else {
                puts("Could not open file.");
                history_undo(&history, &editor);
            }
        } else if (strcmp(command, "save") == 0) {
            if (save_file(&editor, *argument ? argument : NULL))
                puts("File saved successfully.");
            else puts("Save failed. Use: save <filename>");
        } else if (strcmp(command, "close") == 0) {
            if (history_save_undo(&history, &editor)) {
                close_file(&editor);
                history_clear_redo(&history);
                puts("Document cleared.");
            } else puts("Could not clear document.");
        } else if (strcmp(command, "undo") == 0) {
            if (history_undo(&history, &editor)) puts("Undo successful.");
            else puts("Nothing to undo.");
        } else if (strcmp(command, "redo") == 0) {
            if (history_redo(&history, &editor)) puts("Redo successful.");
            else puts("Nothing to redo.");
        } else {
            printf("Unknown command: %s. Type 'help'.\n", command);
        }
    }

    history_destroy(&history);
    editor_destroy(&editor);
    puts("\nGoodbye!");
    return 0;
}
