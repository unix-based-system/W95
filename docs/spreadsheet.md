# Tables and spreadsheets

For a file list, log, or other application-owned data source, submit a callback table. The callback receives a clipped layout for each visible cell. This example renders a million row numbers without storing them:

```c
static void number_cell(s_w95 *ctx, int row, int column, void *user){
    char label[32];
    (void)column;
    (void)user;
    snprintf(label, sizeof(label), "%d", row + 1);
    w95_label(ctx, label);
}

void show_numbers(s_w95 *ctx){
    static s_w95_column columns[] = {{"Record", W95_COL_WEIGHT, 1, 0}};
    w95_table(ctx, "numbers", columns, 1, 1000000, 20, W95_TABLE_HEADER | W95_TABLE_FIXED_HEADER, NULL, number_cell, NULL);
}
```

Use a spreadsheet when the application needs addressable values, permissions, range selection or editing. Create the model once, keep view state between frames, and destroy the model on shutdown:

```c
typedef struct{
    s_w95_sheet *sheet;
    s_w95_sheet_view view;
} s_order_form;

bool order_form_init(s_order_form *form){
    *form = (s_order_form){.sheet = w95_sheet_create(500, 8)};

    if(!form->sheet){
        return false;
    }

    s_w95_sheet_range price_column = {-1, 1, -1, 1};
    s_w95_sheet_style price = {.format = W95_SHEET_CURRENCY, .precision = 2, .align = W95_RIGHT};
    bool ok = w95_sheet_set_style(form->sheet, price_column, &price)
        && w95_sheet_set(form->sheet, 0, 0, (s_w95_sheet_value){.type = W95_SHEET_TEXT, .text = "Unit price"})
        && w95_sheet_set(form->sheet, 0, 1, (s_w95_sheet_value){.type = W95_SHEET_NUMBER, .number = 4.5});

    if(!ok){
        w95_sheet_destroy(form->sheet);
        form->sheet = NULL;
    }

    return ok;
}

void order_form_frame(s_w95 *ctx, s_order_form *form){
    s_w95_sheet_config config = {.type_to_edit = true, .frozen_columns = 1, .flags = W95_SHEET_CONTEXT_MENU};
    w95_sheet_view(ctx, "order lines", form->sheet, &form->view, &config);
}
```

Call `w95_sheet_destroy(form.sheet)` when the form closes. See [the supply-order demo](../demos/widgets/demo_widget_sheet.h) for validation, custom cells, icons and conditional coloring.

![Supply-order spreadsheet in the Widget Gallery](widgets/spreadsheet.png)

## Model and ownership

All indices are zero-based. An `s_w95_sheet_range` contains inclusive `row0, col0, row1, col1`, in that order. For style, access and clear operations, set both row endpoints to `-1` for all rows, or both column endpoints to `-1` for all columns. A wildcard style or permission continues to cover that dimension when the model grows.

| API | Behaviour |
| --- | --- |
| `w95_sheet_create(rows, columns)`, `w95_sheet_create_ex(rows, columns, allocator)`, `w95_sheet_destroy` | Create or release an opaque `s_w95_sheet`. Dimensions may be zero. Creation returns NULL on invalid dimensions or allocation failure. The extended form copies a paired allocator/free interface. Destroy accepts NULL. |
| `w95_sheet_rows`, `w95_sheet_columns`, `w95_sheet_last` | Return the logical dimensions or look up the last populated cell in row-major order. Pass both output pointers to `last`. It returns false for an empty sheet. |
| `w95_sheet_get`, `w95_sheet_set` | Read or replace a single `s_w95_sheet_value`. An invalid read yields an empty value. Set returns false for invalid input or allocation failure. |
| `w95_sheet_get_range`, `w95_sheet_set_range` | Transfer an explicit rectangle to or from a flat row-major array. Pass the array capacity in elements. Writes stage source strings before mutation, including when input values came from the same sheet. |
| `w95_sheet_clear` | Remove values within a rectangle, leaving styles, permissions and headers in place. Setting a single value to `(s_w95_sheet_value){0}` clears one cell. |
| `w95_sheet_insert`, `w95_sheet_remove`, `w95_sheet_resize` | Insert or remove `count` indices starting at `first`. Pass `true` for rows, `false` for columns. Values, custom headings, style and permission rules move with the affected records. Resizing changes the trailing edges and discards data beyond them. |
| `w95_sheet_sort(sheet, column, first_row, row_count, descending)` | Stable sort of whole rows in the supplied interval. Text uses bytewise order, integers and numbers compare numerically, Booleans compare false before true, and empty keys sort last in both directions. Row labels, sizes, images, metadata and covered parts of formatting/permission rules follow their rows. |
| `w95_sheet_set_axis`, `w95_sheet_axis` | Write or read an `s_w95_sheet_axis` for a row (`true`) or column (`false`). Its optional `label` replaces the generated header, and a positive `size` overrides the default pixel size. Zero-initialize the axis to reset both. |
| `w95_sheet_next_axis` | Find a visible row or column starting at the supplied index, inclusive, in direction `1` or `-1`. Returns `-1` at the boundary. |

The `type` member of `s_w95_sheet_value` selects which member to use. `W95_SHEET_TEXT` uses `text`, `W95_SHEET_INTEGER` uses signed 64-bit `integer`, `W95_SHEET_NUMBER` uses finite double `number`, and `W95_SHEET_BOOLEAN` uses `boolean`. Zero initialization gives `W95_SHEET_EMPTY`. The model copies input text and axis labels. Reads return borrowed pointers. Copy a result you need to keep across a mutation or destruction. The model borrows image textures, tooltip strings and metadata pointers for the lifetime of the referring style.

## Formatting and permissions

The active [theme](themes.md) supplies the header, field, alternate row and selection colors. Pair a fixed background with a fixed foreground for legibility in both built-ins. The [side-by-side order sheets](widgets/sheet-themes.png) use the same custom yellow reorder highlight and indigo heading.

Call `w95_sheet_set_style(sheet, range, &style)` to assign a complete `s_w95_sheet_style`. The latest matching style wins, and `w95_sheet_style` retrieves it for a cell. Passing NULL removes the assignment for that exact rectangle. A zero style restores defaults on a subrange without changing any values. The view then calls its optional `style` callback with a temporary copy. Selection and disabled colors take priority over the resulting colors.

| Style members | Meaning |
| --- | --- |
| `foreground`, `background`, `border` | Packed RGBA color, or zero to use the theme. Use `W95_RGBA` for a custom color or any named supplementary color such as `W95_COLOR_YELLOW`. A border overrides the gridline color. |
| `align`, `valign`, `padding` | Horizontal `W95_LEFT`, `W95_CENTER` or `W95_RIGHT`. Vertical `W95_SHEET_MIDDLE` (default), `W95_SHEET_TOP` or `W95_SHEET_BOTTOM`. Padding is in logical pixels. |
| `format`, `precision` | `W95_SHEET_GENERAL` renders the stored number, `W95_SHEET_DECIMAL` fixes decimal places, `W95_SHEET_PERCENT` displays 0.125 as 12.5% at precision 1, and `W95_SHEET_CURRENCY` adds a dollar sign. Precision is clamped to 0–15 for fixed formats. |
| `image`, `image_align` | Optional `s_w95_image` with texture, dimensions and UVs. Align the image and its accompanying caption inside the cell. |
| `tooltip`, `metadata` | Optional hover text and an application-owned pointer. |

`w95_sheet_format(value, style, buffer, capacity)` returns display text. Use its return value, which can refer to the supplied buffer, a literal or the input text. `w95_sheet_parse(text, type, &value)` parses input for the specified type. Empty input clears a value. An empty target infers a Boolean, integer, number or text. Parsing text borrows the input string until it is saved with a setter. `w95_sheet_parse_cell(text, type, style, &value)` also accepts dollar-prefixed fixed-point input for currency cells and percent-suffixed fixed-point input for percentage cells. For example, `$45.25` stores 45.25 and `12.5%` stores 0.125. Unadorned numbers always use underlying units. An integer destination accepts only an exact signed 64-bit result, so `200%` can be entered in an integer cell and `25%` cannot. A text destination keeps the literal string. Grouping separators are unsupported.

`w95_sheet_set_access` installs a rule. `w95_sheet_access` returns the most restrictive matching permission: `W95_SHEET_HIDDEN`, then `W95_SHEET_DISABLED`, then `W95_SHEET_READ_ONLY`, then `W95_SHEET_EDITABLE`. Setting editable removes the rule for that exact rectangle. Hidden rows and columns are skipped in layout. A hidden individual cell has no content and keeps its position within the surrounding grid. Read-only data can be selected and copied. Programmatic setters ignore these interaction permissions.

## View, selection and editing

Pass a distinct, zero-initialized `s_w95_sheet_view` for each persistent widget and a stable label. `w95_sheet_view(ctx, label, sheet, &view, config)` consumes one layout slot. A NULL config uses the defaults. The default view draws both headers, gridlines and resize grips. Row numbers begin at 1. Column letters continue from Z to AA.

| Configuration in `s_w95_sheet_config` | Behaviour |
| --- | --- |
| `row_height`, `column_width` | Default height and width in pixels. Zero uses the theme's control height and an 88-pixel column. The four `min_row_height`, `max_row_height`, `min_column_width`, `max_column_width` bounds constrain resizing (default 8–32767). |
| `frozen_rows`, `frozen_columns` | Number of leading logical indices to keep in view, in addition to the headers. |
| `flags` (`e_w95_sheet_flags`) | Combine `W95_SHEET_NO_ROW_HEADER`, `W95_SHEET_NO_COLUMN_HEADER`, `W95_SHEET_NO_GRID`, `W95_SHEET_STRIPED`, `W95_SHEET_FIXED_SIZES`, and `W95_SHEET_CONTEXT_MENU`. The last flag enables a right-click editing menu. |
| `type_to_edit` | Start a replacement draft when typing into the active cell. F2 and double-click open the existing value. |
| `style` (`w95_sheet_style_fn`) | Receives the sheet, row, column, a temporary style and `user`. Adjust the style for conditional formatting. |
| `draw` (`w95_sheet_draw_fn`) | Receives the context, sheet, row, column, selection flag and `user` inside a clipped cell layout with a stable ID. Submit ordinary widgets and return true to replace the default value renderer. Return false to keep it. A child control can take focus and handle its own keys. |
| `validate` (`w95_sheet_validate_fn`) | Return true to accept a proposed value for the supplied cell. Range edits validate editable destinations before applying the batch. |
| `event` (`w95_sheet_event_fn`), `user` | The callback receives the sheet, event, affected or active coordinates and the shared user pointer. `e_w95_sheet_event` includes `W95_SHEET_EDIT_STARTED`, `W95_SHEET_EDIT_COMMITTED`, `W95_SHEET_EDIT_CANCELLED`, `W95_SHEET_VALUE_CHANGED`, `W95_SHEET_SELECTION_CHANGED` and `W95_SHEET_VALIDATION_FAILED`. |

`w95_sheet_select(&view, row, column, extend, append)` changes the active cell and builds a range. Supply valid model coordinates. Extend uses the current anchor. Append starts another range. `w95_sheet_active` writes the active coordinates and returns false for no selection. `w95_sheet_selection` returns the view's borrowed array and writes the count. `w95_sheet_selected` tests a coordinate for membership. The state supports up to `W95_SHEET_MAX_RANGES` (64) inclusive rectangles. Its `row`, `column`, anchors, `ranges`, `range_count`, `first_row`, `first_column` and `editing` describe the view. Let the widget maintain its pointer, hover and editor bookkeeping.

| Input | Action |
| --- | --- |
| Click, drag, Shift+click, Ctrl+click | Select a cell, select a rectangle, extend from the anchor, or add another selection. Drag outside the viewport to continue scrolling. |
| Row or column header, top-left corner | Select full rows, columns or the whole sheet. Drag header boundaries to resize, or double-click the boundary to fit stored content. |
| Arrows, Shift+arrows | Move between eligible cells or extend the active range. |
| Tab, Shift+Tab, Enter, Shift+Enter | Confirm an edit, then move right, left, down or up. Ctrl+Tab allows normal GUI focus traversal. |
| F2, double-click, Escape | Edit the active value or discard the draft. Custom backends should map the F2 key to `W95_KEY_F2`. |
| Home, End, Ctrl+Home, Ctrl+End | Move to a row edge, the beginning of the sheet or the last populated cell. |
| Page Up, Page Down | Move by a viewport page. |
| Ctrl+A, Delete | Select all cells or clear editable values in the selection. |
| Ctrl+C, Ctrl+X, Ctrl+V | Copy, cut and paste TSV through the platform clipboard callbacks. |
| Ctrl+Z, Ctrl+Y | Undo or redo a user edit, including an entire cut, paste or erase. |

Use `w95_sheet_command(ctx, sheet, &view, config, command)` from your own menu or toolbar. Supported `e_w95_sheet_command` values are `W95_SHEET_COPY`, `W95_SHEET_CUT`, `W95_SHEET_PASTE`, `W95_SHEET_ERASE`, `W95_SHEET_UNDO` and `W95_SHEET_REDO`. It returns true on success. A model retains up to 32 undoable operations. Programmatic changes to data, rules or structure invalidate earlier edit history. Defer changes to sheet structure and commands until callbacks have returned.

The backend contract is the existing `s_w95_platform.get_clipboard` and `set_clipboard` UTF-8 string interface. Copy exports underlying values as TSV with CRLF record separators. Fields containing quotes, tabs or line breaks are quoted, with internal quotes doubled. Multiple ranges use their bounding rectangle and empty fields for gaps. Completely hidden axes are skipped. Paste begins at the active cell, preserves empty fields and clips excess rows and columns. Protected destinations retain their values. Clipboard transfers are limited to 64 MiB. The bundled GLFW backend installs the callbacks automatically.

## Storage and compatibility

The sheet stores populated values in a sorted row-major vector. Cell reads use binary search. Inserting an individual cell may shift later entries. Bulk edits stage their values and merge them with the stored cells in row-major order. This lets a large erase compact the vector in one pass after checking permissions and validation and recording the values needed for undo.

Styles and access rules are sparse rectangles. During painting, the sheet skips groups of rules whose bounds or types cannot affect a visible cell. Many overlapping rules or custom headings still increase lookup cost. Auto-fit scans stored data on demand. Sorting stages a permutation for the requested row interval and can split a rule into multiple rectangles. Copying a large selection takes time proportional to the exported area, including blanks.

The callback table keeps its existing API and application-owned data model. Simple tables do not allocate a sheet or history. Custom spreadsheet display and formatting callbacks can read external data, while built-in editing, sorting and copy operate on the sheet model. Recompile all translation units and custom input adapters together because `W95_KEY_COUNT` has grown. Spreadsheet formulas, XLSX import/export and operating-system clipboard formats other than text are outside this API.

Scrolling advances by whole cells. A single cell larger than its viewport is clipped. Auto-fit measures stored values and images, including multiline text. Applications can set an explicit axis size for custom controls. To edit a value from a custom checkbox, button or dropdown, pass it to `w95_sheet_change(sheet, row, column, value, config)` so permissions, validation, undo history and value-change events apply.
