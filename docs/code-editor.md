# Source code editor

A document owns its UTF-8 source, selection, physical line index, syntax cache, scroll position, folds, line markers and edit history. Create it once and submit it each frame. Render its modeless search dialog at desktop scope, after ending the host window. Multiple documents (including documents in different dock panels) can have independent views. Give simultaneously open search windows unique titles.

```c
s_w95_code *source = w95_code_create("#include <stdio.h>\n\nint main(void){\n    return 0;\n}\n", NULL);

if(source){
    w95_code_mark(source, 2, W95_CODE_BOOKMARK, 0);
}

//<----- in the frame loop, inside the source panel.
bool edited = w95_code_editor(ctx, "Source", source, NULL);

//<----- after ending the host window.
edited |= w95_code_find_dialog(ctx, "Find in source", source, false);

//<----- after the final frame.
w95_code_destroy(source);
```

## Document and editing API

Physical line indices start at zero. Selections use UTF-8 byte offsets, with an inclusive start and exclusive end. Newlines occupy one byte. Reversing the anchor and caret selects the same bytes and changes the active end. The on-screen position uses one-based line and display column numbers.

| Function | Contract |
|---|---|
| `w95_code_create(text, allocator)` | Copies a NUL-terminated UTF-8 string. A null string creates an empty one-line document. CRLF and CR become LF. A null allocator uses the standard allocator. A supplied allocator must provide both callbacks and its user data must outlive the document. Returns an owned `s_w95_code *` or null for malformed UTF-8, an invalid allocator, allocation failure or text at least `INT_MAX` bytes long. |
| `w95_code_destroy(code)` | Frees the document and all storage obtained through its allocator. Accepts null. |
| `w95_code_text(code)` | Borrows the document’s NUL-terminated UTF-8 text. Copy it before attempting any mutation or destroying the document. Returns an empty string for a null document. |
| `w95_code_lines(code)` | Returns the physical line count, including an empty final line after a trailing newline. Returns zero for null. |
| `w95_code_select(code, anchor, caret)` | Sets both byte offsets and requests that the widget reveal the caret. Returns false for null, an out-of-range offset or an offset inside a UTF-8 encoding. |
| `w95_code_selection(code, anchor, caret)` | Writes the current offsets through either or both optional output pointers. A null document yields zero offsets. |
| `w95_code_replace(code, text)` | Replaces the selection, or inserts at an empty selection. Copies and normalizes the string, including a borrowed substring of the document. A successful edit collapses the selection at the inserted text’s end. Returns false for null arguments, malformed input, size/allocation failure or empty insertion into an empty selection. |
| `w95_code_undo(code)`, `w95_code_redo(code)` | Apply one change. Undo restores the original anchor and caret. Returns false when unavailable. A new edit discards redo history. The document retains up to 128 edits, storing the removed and inserted bytes. |
| `w95_code_find(code, needle, case_sensitive, whole_word)` | Searches forward from the end of the selection and wraps once. Selects a match and returns true. An empty query, missing match or null argument returns false. Case-insensitive search uses [simple case folding](fonts.md#format-and-layout-boundaries). Whole-word boundaries treat ASCII letters, digits, underscore and non-ASCII code points as word characters. |
| `w95_code_replace_all(code, needle, replacement, case_sensitive, whole_word)` | Replaces all non-overlapping matches in the original document in one undoable operation. Returns the replacement count, or zero for no matches, invalid input or allocation failure. Replacement text may contain the query or be empty. |
| `w95_code_mark(code, line, markers, color)` | Sets line indicators to any combination of `W95_CODE_BOOKMARK` and `W95_CODE_ERROR`. Zero clears them. Pass a packed color or zero for each indicator’s default. Returns false for an invalid document, line or flag. |
| `w95_code_markers(code, line, color)` | Reads the marker bit mask and optionally writes its packed color. An invalid document or line yields zero for both. |
| `w95_code_fold(code, first_line, last_line, collapsed)` | Sets or clears a fold covering the inclusive physical line range. Its first line stays visible. Returns false for invalid endpoints, a single-line range, or failure to allocate a new fold. Folding preserves nested folds. A selection endpoint inside a newly collapsed range moves to the header. |
| `w95_code_editor(ctx, label, code, options)` | Places and draws the widget. The label scopes its ID. The editor expands on both axes with a preferred height of 160 logical pixels. Null options select the defaults below. Returns true on a user text mutation in this call, including undo/redo. Selection, marker and view changes return false. |
| `w95_code_open_find(code, replace)` | Requests opening the document’s search window on the next dialog submission. Set `replace` for replacement controls. Accepts a null document. |
| `w95_code_find_dialog(ctx, title, code, read_only)` | Submits the shared modeless find/replace dialog if open. Pass the same read-only setting as the editor. Its query and replacement fields each hold up to 255 bytes. Returns true if the dialog changed document text. |

Programmatic document operations work independently of view permissions. Failed edits preserve the logical text, line count and edit history. An edit keeps markers on its first physical line and trailing unaffected lines, removes metadata on deleted lines and opens folds intersecting the edit. Replace All changes the span from the first to the last match as a single replacement. Undo restores text and selection. Marker and folding changes are view annotations outside the undo history.

## View options

`s_w95_code_options` is borrowed for one call. Its `flags` field is a bit mask, `tab_width` sets the number of columns between tab stops (default 4, maximum 32), `lexer` selects a tokenizer and `user` is passed to the tokenizer. Null `lexer` selects the built-in C/C++ tokenizer. An explicit options structure with zero flags draws plain editor chrome with syntax colors and a marker margin.

| Flag | Behavior |
|---|---|
| `W95_CODE_LINES` | Adds physical line numbers to the gutter. |
| `W95_CODE_FOLDING` | Shows fold controls and applies stored folds. Click the box beside a multiline brace block to collapse or expand it. |
| `W95_CODE_INDENT` | Enter copies the current line’s leading tabs and spaces up to the insertion point. |
| `W95_CODE_SPACES` | Tab inserts enough spaces to reach the next tab stop. With this flag clear, Tab inserts a literal tab. |
| `W95_CODE_BRACKETS` | Outlines matching braces, brackets and parentheses at or immediately before the caret. Colors classified as strings and comments exclude delimiters from matching. |
| `W95_CODE_CURRENT_LINE` | Shades the caret’s physical line, including wrapped segments. |
| `W95_CODE_POSITION` | Shows the caret line and tab-expanded column in the status strip. |
| `W95_CODE_WRAP` | Wraps at display-column boundaries and uses a vertical scrollbar. With wrapping off the editor provides both scrollbar axes. |
| `W95_CODE_WHITESPACE` | Displays a dot for spaces and a chevron for tabs. |
| `W95_CODE_READ_ONLY` | Allows navigation, selection, copying and searching while protecting document text from user edits. |
| `W95_CODE_DEFAULT` | Enables lines, folding, automatic indentation, tabs to spaces, bracket matching, current-line highlighting and position display. |

Click or drag in the text to place or extend a selection. Double-click selects a word. Shift extends keyboard selection. Click the marker margin to toggle a bookmark and the line number to select a line. Arrow keys, Page Up/Down, Home/End and Ctrl+Home/End navigate. Ctrl+A selects all. Ctrl+C/X/V use the host clipboard. Ctrl+Z undoes and Ctrl+Y or Ctrl+Shift+Z redoes. Ctrl+F and Ctrl+H request the find or replace dialog. Ctrl+Tab moves focus out of an editable document. The mouse wheel scrolls vertically and Shift+wheel scrolls horizontally when wrapping is disabled.

## Source fonts

The default editor keeps the embedded 8 × 15 source cells and 16-pixel rows even when the surrounding UI uses a different font. Set only `font_size` to scale the embedded cells. For a custom face, load the font once and pass its context-local handle with each editor call.

```c
//<----- during setup.
s_w95_font mono = w95_font_load_file(ctx, "Mono.ttf", "Source", 0u);
s_w95_code_options view = {.flags = W95_CODE_DEFAULT | W95_CODE_WRAP};

if(mono != W95_FONT_INVALID){
    view.font = mono;
    view.font_size = 18.0f;
}

//<----- inside the panel each frame.
bool edited = w95_code_editor(ctx, "Source", source, &view);
```

Set `font = W95_FONT_CURRENT` to follow the active UI face. With a custom handle or `W95_FONT_CURRENT`, zero `font_size` inherits the current UI size. The editor restores the previous font before returning. It does not retain the handle between frames. Change the options before submitting another frame if the application removes the font.

Custom source cells use the rounded advance of `M` and the selected line height. The row adds one pixel of leading and reserves a minimum of 14 pixels for gutter markers. Wrapping, tab stops, selection, caret placement, scrolling and mouse input all use the same grid. The editor centers each glyph in its cell and clips overhangs. It skips pair kerning between cells. Choose a monospaced face that covers the source language to avoid clipping wide glyphs. Fallback ranges and the dynamic atlas work as they do for UI text.

## Highlighting and rendering

The active [theme](themes.md) supplies plain text and the five syntax colors. Changing a palette redraws the same token classifications and preserves document selection, caret, folds and history.

![Source editor under the classic and dark palettes](widgets/code-themes.png)

A `w95_code_lexer_fn(text, bytes, state, token, user)` receives a borrowed span starting at the next token, bounded by the current physical line. It sets `*token` to an `e_w95_code_token` value and returns the length consumed in bytes. Return a positive length ending at a UTF-8 boundary. The widget falls back to one plain code point if the length is invalid. The text span can include punctuation or whitespace and ends before the newline. Treat the span as length-delimited. The callback may update `*state` to continue a construct across tokens or lines. The initial state is zero. Keep a given callback and user pointer’s tokenization deterministic across frames. Switching the callback or user pointer refreshes the cache.

`e_w95_code_token` includes `W95_CODE_PLAIN` for ordinary text and structural delimiters, `W95_CODE_KEYWORD`, `W95_CODE_NUMBER`, `W95_CODE_STRING`, `W95_CODE_COMMENT` and `W95_CODE_DIRECTIVE`. The built-in `w95_code_c_token` implements this signature and accepts a null user pointer. It classifies C and C++ keywords, ordinary escaped string and character literals, numeric tokens, preprocessor directive names, line comments and multiline block comments. Full preprocessing, compiler diagnostics and C++ raw-string delimiter tracking are outside this lexical scanner. Applications can supply another lexer for a different language and use `w95_code_mark` for their own diagnostics.

The widget uses the existing painter, clipping, focus, scrollbar and clipboard APIs. A cached index maps byte offsets and visible rows to physical lines by binary search. The renderer issues glyphs only for the visible rows and columns. Local edits move the affected tails of the contiguous text, token and line buffers. Layout resumes at the earliest affected line and reuses the remaining layout once row positions, maximum width, folds and lexical state agree with the cache. An append can reuse the entire preceding layout. Changing the wrap width requires a layout pass over the document.

Matching an uncached bracket may scan the document. The common ASCII path seeks directly to a display column. Long tabbed or multibyte lines use sparse byte and column checkpoints to avoid measuring the entire line while scrolling. If the optional index allocation fails, column measurement still works by scanning that line. The editor operates on Unicode code points and uses one display cell per code point. Grapheme clustering, bidirectional layout and shaping require a different text engine.

The shared alpha atlas contains the original proportional UI font and a separate pre-rasterized, 12-pixel, fixed-advance font for source text. Both use `W95_FONT_TEXTURE` and the existing atlas upload API. Custom renderers must allocate `W95_FONT_WIDTH * W95_FONT_HEIGHT` bytes. The built-in glyph repertoire covers printable ASCII, Latin-1 and selected punctuation and symbols, with a fallback glyph for other code points. Text operations preserve Unicode outside the glyph repertoire. See the [embedded font license](font-license.md).
