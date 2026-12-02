# Hierarchy and list widgets

Use `w95_tree_table` for editable hierarchical data, `w95_column_view` for browsing one branch at a time, and `w95_virtual_list` for flat callback data. The original `w95_tree`, `w95_listbox`, `w95_icon_view` and `w95_table` keep their existing APIs. The Widget Gallery demonstrates these views with project files, build options and 500,000 generated build records.

## Building and changing a hierarchy

`s_w95_hierarchy` is an opaque index over a forest of `s_w95_tree_node` records. Source array indices become stable node IDs. Parent `-1` denotes the virtual root. Forests may contain multiple top-level nodes. The model stores node labels, depth, parent and child relationships, sibling order, expansion and a cached projection of expanded nodes. A tree table and a column browser can share one model.

| Function | Parameters, result and ownership |
| --- | --- |
| `w95_hierarchy_create(nodes, count, allocator)` | Copies `count` preorder records including their initial expansion flags. Roots have depth 0, and depth may increase by at most one per record. The array can be released immediately. Each label string is borrowed until replaced or the model is destroyed. `NULL` labels display as empty. A count of zero accepts `NULL` nodes. Supply a complete `s_w95_allocator` or `NULL` for the default allocator. Returns a caller-owned model, or `NULL` on invalid input, unrepresentable size or allocation failure. |
| `w95_hierarchy_destroy(tree)` | Releases the model and its indices through the allocator used at creation. Accepts `NULL`. |
| `w95_hierarchy_parent(tree, node)` | Returns the parent ID, or `-1` for a root or invalid ID. |
| `w95_hierarchy_children(tree, parent)` | Returns the direct child count, or zero for an invalid parent. Use `-1` to count roots. |
| `w95_hierarchy_child(tree, parent, ordinal)` | Resolves a zero-based sibling ordinal under `parent` in the current sort order. Returns a stable node ID or `-1` on invalid input. |
| `w95_hierarchy_label(tree, node)` | Returns the borrowed label string. Missing labels and invalid nodes return an empty string. |
| `w95_hierarchy_set_label(tree, node, label)` | Assigns a borrowed label, which may be `NULL`. Returns true for a valid node. |
| `w95_hierarchy_expanded(tree, node)` | Returns true for an expanded branch. Invalid nodes and leaves return false. |
| `w95_hierarchy_expand(tree, node, expanded)` | Changes a branch's expansion. Returns true only on change. A collapsed ancestor retains its descendants' expansion states. |
| `w95_hierarchy_sort(tree, column, descending, compare, user)` | Reorders siblings independently. Column `-1` restores source order. Column 0 defaults to bytewise label comparison. Other columns require `compare`. Equal keys retain source order in either direction. Returns false for an invalid request. Call again after changing a sort key to refresh the order. |

`w95_tree_compare_fn(left, right, column, user)` compares two stable node IDs. Return a negative, zero or positive integer. The library applies descending order. Callbacks should read the model without changing it during a sort or draw. To replace the topology, create a new model from a new preorder array and destroy the previous model after successful creation.

Creation uses one allocation proportional to node count. Sorts reuse the projection buffer as scratch space. Sorting costs at most O(n log n). The first tree-table submission after creation, expansion or sorting rebuilds the visible index in O(n). Subsequent frames visit the viewport, with constant-time translation between row and node ID. Selection ranges can touch the whole bitset when replacing a selection.

## Tree table

`w95_tree_table(ctx, label, tree, columns, column_count, row_height, height, view)` places a tree table in the current layout. `columns` points to `column_count` writable `s_w95_column` descriptors. Dragging a heading separator updates `override_width`. The first column holds the hierarchy. Click its heading to sort labels. Supply a comparator to enable sorting of other columns. `row_height` and `height` use logical pixels. A nonpositive row height uses the style row height and a nonpositive height uses six style rows. The return value reports selection, active cell, expansion, content or sort changes. Read the column descriptors directly for width changes.

`s_w95_tree_view` is application-owned and persists across frames.

| Member | Behavior |
| --- | --- |
| `node`, `column` | Active stable node ID and zero-based column. Initialize `node` to `-1` for no selection. Assign these fields to navigate programmatically. Expand the ancestors first to reveal a hidden node. When a branch collapses, the active cursor moves to its visible ancestor. |
| `selection` | Optional writable packed bitset with at least `(count + 7) / 8` bytes, using size arithmetic wide enough for `count + 7`. Bit `node % 8` of byte `node / 8` represents the node. Omit for single selection. Change bits directly to set programmatic selection independently of the active cursor. |
| `row_flags`, `column_flags` | Optional arrays of `unsigned` with one entry per source node or column. Flags combine with those in each cell. |
| `cell` | Optional `w95_tree_cell_fn(node, column, user)` returning a cell by value. Omit to show just the tree labels. Data is fetched for painting and for input permission checks. |
| `compare`, `user` | Optional sibling comparator and the application pointer passed through to both callbacks. |

`s_w95_item_cell` describes one cell. Return a zero-initialized descriptor with any applicable fields set. Each pointer is borrowed for the synchronous use of that descriptor. A writable `edit` buffer or `check` value refers to application state that persists between calls.

| Member | Behavior |
| --- | --- |
| `text`, `image` | Optional UTF-8 caption and `s_w95_image` displayed together. `NULL` text falls back to the node label in column 0 and an empty string elsewhere. The application owns the texture. |
| `edit`, `capacity` | Optional writable, NUL-terminated UTF-8 buffer and byte capacity including its terminator. Its text takes precedence over `text`. F2, Enter or a double click opens the standard single-line editor with selection and clipboard support. Changes publish as typed. Escape or Enter leaves the editor. |
| `check` | Optional pointer to a writable check state. Values are 0 for clear, 1 for checked, and 2 for mixed. Click the box or press Space on its active cell to change it. |
| `flags` | Bitwise combination of `e_w95_item_flag` values. Zero enables ordinary editing. |
| `foreground`, `background` | Optional packed `s_w95_color` overrides. Zero uses the style. Selected cells use the shared selection palette. |

`W95_ITEM_DISABLED` suppresses direct activation and editing and draws disabled text. A disabled row is skipped during list range selection. `W95_ITEM_READ_ONLY` permits selection and browsing while protecting the associated buffer and checkbox. `W95_ITEM_THREE_STATE` cycles a checkbox through clear, checked and mixed. With the flag clear, checking cycles between clear and checked. Programmatic assignments to application data are independent of these UI flags.

Up/Down, Home/End and Page Up/Down navigate rows. In the first column, Right expands a branch or moves to its first child, and Left collapses or moves to its parent. Ctrl+Left/Right moves between columns regardless of expansion. Ctrl-click toggles a row, Shift extends from the selection anchor, and Ctrl+A selects enabled visible rows. Ctrl+Space toggles the active row's selection independently of its checkbox.

```c
s_w95_tree_node records[] = {{"Sources", 0, true}, {"main.c", 1, false}};
s_w95_hierarchy *files = w95_hierarchy_create(records, 2, NULL);
s_w95_column columns[] = {{"Filename", W95_COL_FIXED, 140, 0}};
s_w95_tree_view view = {.node = -1};

//<----- submit inside the frame while files is available.
w95_tree_table(ctx, "Project", files, columns, 1, 20, 180, &view);

//<----- release at application teardown.
w95_hierarchy_destroy(files);
```

## Column browser

`w95_column_view(ctx, label, tree, column_width, height, selected)` displays the roots and successive sibling lists for the selected path. `column_width` must be positive. `height` is the frame height in logical pixels. `selected` is a writable stable node ID or `-1`. Selecting a branch displays its children in the next column, independently of tree-table expansion. Column order follows the shared model's sibling order. Use the horizontal scrollbar for a path wider than its container. The return value reports a selection change. Right enters the highlighted branch and Left returns to its parent. Each sibling list supports mouse selection, Up/Down, Home/End, Page Up/Down and vertical scrolling.

## Virtual list and checklist

`w95_virtual_list(ctx, label, count, row_height, height, selected, selection, item, offset, user)` displays `count` logical rows. Only clipped-in rows call the existing `w95_icon_fn item(index, user)` to fetch a borrowed caption and optional image. The caption may use a scratch buffer valid until the next call. The callback is required for a nonempty list. Use a fixed `row_height` in logical pixels, or a nonpositive value for the style row height. `height` defaults to six style rows when nonpositive. `selected` is a writable cursor index, initially `-1` if empty. `selection` is an optional application-owned packed bitset with the same convention as the tree table. The return value reports selection or cursor changes. The view stores a scroll position and selection anchor and allocates no per-item storage.

For variable row heights provide `w95_row_offset_fn offset(boundary, user)`. It returns the cumulative logical pixel position of the boundary, starting at zero, increasing strictly through `boundary == count`. Each row height must fit in an `int` and the total extent must fit within `INT64_MAX / 2`. The function uses a binary search to find the first clipped-in row. Boundary lookups may occur outside the viewport. For constant-time lookups, compute offsets arithmetically or supply an application index. Very large extents use a scaled scrollbar while keyboard navigation retains exact row indices. A `NULL` callback selects fixed-height arithmetic.

`w95_checklist(ctx, label, items, count, height, selected, selection)` uses the same list view and selection conventions. Supply `count` writable `s_w95_check_item` values. Each record has a borrowed UTF-8 `label`, an independent integer `check` state and optional `flags` from `e_w95_item_flag`. Click a box or press Space to toggle it. Ctrl+Space changes selection without changing its check state. Ctrl+A selects enabled items. Set `items[i].check` directly to change a state programmatically. The return value includes checkbox, selection and cursor changes. A zero count accepts `NULL` items.
