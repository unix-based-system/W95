# Calendar, completion, dialogs and controls

Widget labels scope the existing focus, popup, and editor state. Submit controls during a frame and give siblings distinct labels or ID scopes. Widgets borrow their arguments during the call. Keep application values and text buffers alive between calls to retain edits. Text capacities include the terminating NUL. The context owns and releases its reusable interaction and filtering buffers.

## Search fields, autocomplete and bitmap combos

All three editable variants take `ctx, label, buffer, capacity, items, count, selected`. Supply a writable UTF-8 buffer, an array of borrowed NUL-terminated suggestions and a writable source index. Use `-1` for free text. Empty collections accept a null items pointer. Null entries and suggestions too long for the edit buffer are skipped. The return value reports a published text or selection change. In particular, a search field can drive results on every keystroke with a zero-length suggestions list.

| Function | Behavior |
| --- | --- |
| `w95_search_field(..., options)` | Draws a magnifying glass and an editable search field. Free text is published immediately. |
| `w95_autocomplete(..., options)` | Adds the same suggestion mechanism to a plain single-line text field. |
| `w95_edit_combo_ex(..., allow_custom, options)` | Adds a dropdown button. Set `allow_custom` to publish text as typed. Otherwise the application buffer and index retain the committed item while the user edits a private draft. Enter or a click commits a suggestion. Escape dismisses the draft. |
| `w95_edit_combo(..., allow_custom)` | Uses the same engine with default case-insensitive substring matching and eight visible suggestions. |
| `w95_bitmap_combo(ctx, label, items, images, count, selected)` | A selection-only combo. The array of `s_w95_image` values parallels the source labels. The current item and visible dropdown rows draw their image. A null image array gives a text-only combo. Returns true on a selection change. |
| `w95_match_text(item, query, options, offset, length)` | Tests one item. Optional outputs receive the matched UTF-8 byte offset and length on success or zeros on a miss. An empty query matches all items, including an empty string. Null item or query returns false. |

Typing opens the suggestions. Down opens the dropdown, arrows and Page Up/Down move the highlight, and Enter or a click accepts it. The dropdown keeps typing in the editor while the results change. Tab and Shift+Tab dismiss the suggestions and move focus to the next or previous control. A highlighted suggestion keeps its source identity when the presentation order changes. Clearing the query restores the full list in display order. Selection always uses the source index.

`s_w95_completion` can be zero-initialized or omitted. All pointers in the structure are borrowed.

| Field | Effect |
| --- | --- |
| `mode` | `e_w95_match` supports `W95_MATCH_SUBSTRING` (default), `W95_MATCH_PREFIX`, and `W95_MATCH_EXACT`. |
| `case_sensitive` | Compare bytes exactly. The default matcher uses [simple case folding](fonts.md#format-and-layout-boundaries) for ASCII and common Latin, Greek and Cyrillic letters. |
| `match`, `user` | Optional `w95_match_fn(item, query, offset, length, user)` replaces the built-in matcher for nonempty queries. Return true to include the item. Write an in-bounds byte span at code point boundaries for highlighting, or length zero for no underline. |
| `highlight` | Underlines the matching span in visible results. |
| `complete` | When typing at the end yields a unique prefix match, inserts the full item and selects its suffix so further typing replaces it. |
| `visible` | Maximum number of visible suggestions. Nonpositive values use eight. The popup also fits the available screen space. |
| `placeholder`, `clear_button` | Empty-field hint and optional clear button for search and plain autocomplete fields. Editable combos retain their dropdown button. |
| `no_results` | Optional caption for an empty result set. By default restricted combos display “No matches” and free-entry controls close an empty popup. |
| `order` | Optional array of `count` source indices in presentation order. Supply a permutation for a sorted view. Out-of-range entries are skipped. |
| `images` | Optional array of `count` image descriptors indexed by source index. Editable bitmap combos use it for the selected item and suggestions. The application owns the textures. |
| `revision` | Zero rescans the collection while the list is open, including mutable values. A nonzero revision reuses the filtered index between frames. Change the revision when editing strings, the contents of an existing order array, or data read by a matching callback. Changing the query, match mode, case sensitivity, order pointer, collection pointer or matching callback and its user pointer invalidates the cache automatically. |

```c
const char *const pairs[] = {"BTC-EUR", "ETH-EUR", "PEPE-EUR", "BTC-USD", "ETH-USD"};
s_w95_completion options = {.visible = 5, .highlight = true, .placeholder = "Market"};
w95_edit_combo_ex(ctx, "Market", query, sizeof(query), pairs, 5, &selected, true, &options);
```

With this input, `BTC` matches source indices 0 and 3. `EUR` matches 0, 1 and 2. The caller's array keeps its original order.

## Calendar

`w95_calendar(ctx, label, calendar, options)` places a permanently visible Gregorian calendar. Set a size policy with `w95_layout_next_hint`. The return value is a bit mask. `W95_CALENDAR_NAVIGATED` reports a cursor change. `W95_CALENDAR_SELECTED` reports an accepted selection, including a repeated selection. Zero means no event or invalid input. The popup date picker uses the same grid, bounds and navigation logic.

| Type | Fields and ownership |
| --- | --- |
| `s_w95_calendar` | Caller-owned state. `cursor` determines the active day and displayed month. `first` and `last` are the inclusive, ordered selection endpoints. `extending` indicates that range selection is waiting for its second endpoint. Set the cursor or selection before submission to navigate or select programmatically. |
| `s_w95_calendar_options` | Optional. `minimum` and `maximum` are inclusive. A zero year leaves that bound open. `today` supplies the host's current date and is outlined. A zero cursor initially uses `first`, then `today`. Supported years are 1–9999. |
| `first_weekday`, `week_numbers`, `range` | Monday is 0 and Sunday is 6. Enable week numbers to show the ISO week of the Thursday in each displayed row. Enable range mode to accept two successive endpoints. Switching to single-date mode retains the first endpoint. A disabled date anywhere in the proposed range prevents acceptance. |
| `s_w95_calendar_mark` | A date, optional packed indicator `color` and `disabled` flag. Supply a borrowed array with `options.marks` and `mark_count`. A disabled mark remains visible for navigation. |

Tab focuses the grid. Left/Right moves one day, Up/Down one week, Home/End chooses the first/last day in the month, Page Up/Down changes the month and Ctrl+Page Up/Down changes the year. Enter or Space accepts the cursor date. The month buttons are always available, with extra year buttons on a sufficiently wide standalone calendar.

## Standard dialogs

Submit each open dialog at desktop scope once per frame. Use a unique window title and a persistent writable `bool open`. Set `modal` to route input through the existing modal MDI surface. Set it to false to let other windows receive focus. A newly opened input or find dialog gives keyboard focus to its first visible field. For dialogs opened independently of an input gesture, submit a newly opened modal before interactive siblings on the opening frame.

| Function | Parameters and result |
| --- | --- |
| `w95_input_dialog(ctx, title, open, modal, draft)` | Edits a caller-owned `s_w95_prompt`. Returns `W95_DIALOG_NONE` while open, `W95_DIALOG_YES` on OK, or `W95_DIALOG_CANCEL` on Escape, Cancel or title close. Closes after either decision. Use a separate draft to discard changes on cancellation. |
| `w95_progress_dialog(ctx, title, open, modal, message, fraction, cancellable)` | Displays progress and returns immediately to the frame loop. A negative fraction selects the animated indicator, 0 through 1 fills a segmented bar, and a fraction of at least 1 closes with `W95_DIALOG_YES`. Allow cancellation to show Cancel and the close button and return `W95_DIALOG_CANCEL` when requested. The host performs the work and handles cancellation. |
| `w95_find_dialog(ctx, title, open, modal, draft)` | Displays find and optional replace fields and returns an `e_w95_find_action`. `W95_FIND_NONE` means idle. `W95_FIND_NEXT`, `W95_FIND_REPLACE` and `W95_FIND_ALL` request actions while keeping the window open. `W95_FIND_CLOSED` reports dismissal. The host applies actions to its own data. |
| `w95_directory_dialog(ctx, title, open, modal, directory, files, user)` | Uses the same callback directory provider, breadcrumbs, details and icon views as `w95_file_dialog`. The writable directory ID tracks navigation. Double-click a folder to enter it. Select a folder and choose **Select folder**, or accept the current directory when no entry is selected. Returns the same decision values as the input dialog. Only successful provider lookups can publish a folder choice. |

`s_w95_prompt.kind` is an `e_w95_prompt` value. `message` labels the field. For `W95_PROMPT_TEXT`, supply a writable `text` and byte `capacity`. `W95_PROMPT_INTEGER` edits `integer` and `W95_PROMPT_FLOAT` edits `real`. Numeric input must parse completely, be in range and be finite. For `W95_PROMPT_ITEM`, supply borrowed `items`, their `count`, and a writable source index in `selected`. A missing or invalid choice disables acceptance.

`s_w95_find` borrows the caller's writable `query` and optional `replacement` text buffers, each with its own byte capacity (`query_capacity`, `replacement_capacity`). Omit the replacement buffer for a find-only dialog. The caller retains the `case_sensitive` and `whole_word` checkbox values. An empty query disables search actions.

## Dials, shortcuts and organizers

| Function or type | Contract |
| --- | --- |
| `w95_dial_int(ctx, label, value, minimum, maximum, step, options)`, `w95_dial_float(...)` | Edit the pointed-to value within an increasing inclusive range using a positive step. Click or drag around the face, scroll over it, or focus it and use arrows or Home/End. Return true on change. Invalid bounds or step return false. |
| `s_w95_dial_options` | `ticks` requests up to 64 ticks along the arc. `show_value` draws a numeric readout. Zero initializes a plain dial. |
| `w95_shortcut_editor(ctx, label, shortcut, conflict, user)` | Click or activate with Enter/Space to start capture. The next supported key and its modifiers replace the binding. Unmodified Delete/Backspace clears it. Unmodified Escape cancels capture. Returns true on a changed binding. Optional `w95_shortcut_conflict_fn(proposed, user)` returns true to reject a collision and continue capturing. |
| `s_w95_shortcut` | Caller-owned `assigned`, `key` of type `e_w95_key`, and `ctrl`, `alt`, `shift` flags. A zero initializer represents an unassigned shortcut. |
| `w95_shortcut_format(shortcut, buffer, capacity)` | Writes a NUL-terminated readable label when given storage. Returns the full required character count excluding the NUL. Use a null buffer or zero capacity to measure. |
| `w95_toolbox(ctx, label, sections, count, accordion, content, user)` | Draws headers and calls `w95_section_fn(ctx, section_index, user)` inside an expanded section's clipped child layout. The callback may submit arbitrary widgets. A null callback draws headers alone. Returns true when expansion changes. Set `accordion` to keep one section expanded at a time. |
| `s_w95_section` | Each caller-owned record contains a borrowed `label`, optional `image`, content sizing policy `size` and writable `expanded` flag. Set expansion programmatically before drawing. |
| `w95_hyperlink(ctx, label, visited, activate, user)` | Draws an underlined link. Click or press Enter/Space while focused to activate, set the optional caller-owned visited flag, and invoke optional `w95_link_fn(user)`. Returns true on activation. The host chooses how to handle the destination. |
| `w95_activity(ctx, steps_per_second)` | Draws a moving group of Windows-style progress blocks. Its preferred height follows the theme. Positive speed advances the indicator using the frame's monotonic input time. Schedule frames while it is visible to animate it. |

The shortcut editor uses the library's portable key codes. In addition to existing navigation, editing and letter keys, backends can submit `W95_KEY_0` through `W95_KEY_9`, `W95_KEY_F1` through `W95_KEY_F12`, `W95_KEY_INSERT`, `W95_KEY_MINUS`, `W95_KEY_EQUAL`, `W95_KEY_LEFT_BRACKET`, `W95_KEY_RIGHT_BRACKET`, `W95_KEY_SEMICOLON`, `W95_KEY_APOSTROPHE`, `W95_KEY_COMMA`, `W95_KEY_PERIOD`, `W95_KEY_SLASH`, `W95_KEY_BACKSLASH`, and `W95_KEY_GRAVE_ACCENT`. The GLFW adapter maps these physical key identities. Modifier state comes from the existing input flags.
