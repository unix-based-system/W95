# Widget layouts

A window, tab page, group, panel or splitter pane provides a client area. Submit widgets inside that client and W95 places them with a grid, horizontal box or vertical box. Geometry uses logical pixels. The window manager still owns the initial placement, movement and resizing of windows.

## Building a form

Each client starts as a vertical box. Configure a different arrangement before submitting its first child. A box uses submission order. A grid uses zero-based rows and columns. An omitted cell takes the next free position in row-major order, skipping cells already covered by an explicitly placed sibling or span.

```c
typedef struct{
    bool open;
    bool enabled;
    int page;
    char name[64];
} s_preferences;

/*========================================================================*/

static void show_preferences(s_w95 *ctx, s_preferences *prefs){
    const s_w95_tab tabs[] = {{.label = "General"}, {.label = "Preview"}};
    s_w95_rect initial = {40, 40, 380, 260};

    if(!w95_begin_window(ctx, "Preferences", initial, &prefs->open, W95_WINDOW_DEFAULT)){
        return;
    }

    if(w95_tabs_begin(ctx, "Pages", tabs, 2, &prefs->page)){
        if(prefs->page == 0){
            if(w95_group_begin(ctx, "Account")){
                w95_layout_grid(ctx, 2);
                w95_label(ctx, "Name");
                w95_edit(ctx, "##name", prefs->name, sizeof(prefs->name), false);
                w95_layout_next_cell(ctx, (s_w95_cell){.row = 1, .column_span = 2});
                w95_checkbox(ctx, "Enabled", &prefs->enabled);
                w95_group_end(ctx);
            }
        }else{
            w95_label(ctx, prefs->name);
        }

        w95_tabs_end(ctx);
    }

    w95_layout_next_hint(ctx, (s_w95_layout_hint){.y = {.preferred = w95_style(ctx)->control_h, .policy = W95_SIZE_FIXED}});

    if(w95_panel_begin(ctx, "Actions", 0)){
        w95_layout_box(ctx, W95_LAYOUT_HBOX);
        w95_layout_spacer(ctx, (s_w95_layout_hint){.x.policy = W95_SIZE_EXPANDING});

        if(w95_button(ctx, "Close")){
            prefs->open = false;
        }

        w95_end_container(ctx);
    }

    w95_end_window(ctx);
}
```

The tab strip, group caption and window chrome reserve their own space. The children see the padded client after those decorations. `w95_client_rect` returns the client bounds. `w95_last_rect` returns the most recently submitted slot. A custom widget calls `w95_layout_slot` and uses the returned rectangle for drawing and hit testing. Keyboard traversal follows widget submission order, including when a grid reorders items visually.

## Measurements and size policies

Each axis of `s_w95_layout_hint` has an independent `s_w95_dimension` with `minimum`, `preferred`, `maximum` and `policy`. All three dimensions take nonnegative logical pixels. A zero maximum is unbounded. The solver clamps the preference to the explicit limits.

| Policy | Behavior on that axis |
| --- | --- |
| `W95_SIZE_DEFAULT` | Uses the widget or child layout policy. A plain retained leaf defaults to preferred sizing. |
| `W95_SIZE_FIXED` | Uses the preferred size as both limits. |
| `W95_SIZE_MINIMUM` | Can grow from the preferred size. |
| `W95_SIZE_MAXIMUM` | Can shrink from the preferred size. |
| `W95_SIZE_PREFERRED` | Can grow or shrink around the preferred size. |
| `W95_SIZE_EXPANDING` | Can grow or shrink and takes surplus ahead of ordinary preferred items. |
| `W95_SIZE_MINIMUM_EXPANDING` | Takes surplus and uses the preferred size as the minimum. |
| `W95_SIZE_IGNORED` | Starts at the explicit minimum and participates in surplus allocation. |

Ordinary buttons measure their captions, images and theme decorations. Single-line controls use the theme height. A plot, table, code editor or multiline text field can expand in both directions. Use `w95_layout_next_hint` before an individual widget to change its policy. For immediate widgets a zeroed axis keeps the widget default, and an override with a zero preference uses the widget's measured preference. A spacer takes the supplied hint directly. Two expanding spacers on opposite sides of a group can center it. A fixed spacer reserves its preferred size.

Use `w95_layout_next_align(ctx, horizontal, vertical)` before a widget. `W95_LAYOUT_START` aligns left or top, `W95_LAYOUT_END` aligns right or bottom, and `W95_LAYOUT_CENTER` centers the preferred extent on that axis. `W95_LAYOUT_FILL` uses available space up to the item's maximum. Text alignment inside a label remains a separate property.

To configure a client's tracks, borrow its tree with `w95_layout_tree_current(ctx)` after selecting the layout type. This pointer belongs to the context and should be used within the current client submission. The following settings give the first column its measured width and the second column a minimum of 120 pixels plus the available surplus.

```c
w95_layout_grid(ctx, 2);
s_w95_layout_tree *grid = w95_layout_tree_current(ctx);
w95_layout_margins(grid, 8, 6, 8, 6);
w95_layout_spacing(grid, 8, 4);
w95_layout_track(grid, false, 1, (s_w95_dimension){.minimum = 120}, 1);
```

Margin order is left, top, right, bottom. Spacing order is horizontal, vertical. Pass `true` for row tracks and `false` for column tracks. When there is surplus, tracks with stretch receive it in proportion to their weights up to their maxima, followed by expanding tracks and then other tracks that still have room. A fixed track uses `W95_SIZE_FIXED` with a preferred size. The grid expands as cells are added. Declare empty tracks with `w95_layout_grid_size` or configure individual empty tracks with `w95_layout_track`. Storage on each axis scales with its highest declared or occupied index. `W95_LAYOUT_MAX_TRACKS` defaults to 1,048,576 tracks per axis and can be configured before including the implementation.

## Retaining an explicit hierarchy

Create a tree when your application knows the complete hierarchy ahead of submission, needs stable handles for moves and visibility changes, or needs to measure geometry without rendering. Each widget entry is a geometry slot. The application still owns edit buffers, values, callbacks and models. In an explicit tree the application supplies the measurement hints. Update the hint if a caption, image or other source of intrinsic size changes.

```c
typedef struct{
    s_w95_layout_tree *root;
    s_w95_layout_tree *actions;
    uint64_t editor;
    uint64_t apply;
} s_editor_layout;

/*========================================================================*/

static bool editor_layout_init(s_editor_layout *layout, int control_height){
    *layout = (s_editor_layout){0};
    layout->root = w95_layout_create(W95_LAYOUT_VBOX);
    layout->actions = w95_layout_create(W95_LAYOUT_HBOX);

    if(!w95_layout_add_layout(layout->root, (s_w95_cell){0}, layout->actions)){
        w95_layout_destroy(layout->actions);
        w95_layout_destroy(layout->root);
        *layout = (s_editor_layout){0};
        return false;
    }

    s_w95_layout_hint expand = {.x.policy = W95_SIZE_EXPANDING, .y.policy = W95_SIZE_EXPANDING};
    s_w95_layout_hint button = {
        .x = {.preferred = 76, .policy = W95_SIZE_FIXED},
        .y = {.preferred = control_height, .policy = W95_SIZE_FIXED}
    };
    w95_layout_spacing(layout->root, 4, 4);
    uint64_t spacer = w95_layout_add_spacer(layout->actions, (s_w95_cell){0}, (s_w95_layout_hint){.x.policy = W95_SIZE_EXPANDING});
    layout->apply = w95_layout_add_widget(layout->actions, (s_w95_cell){0}, button);
    layout->editor = w95_layout_add_widget(layout->root, (s_w95_cell){0}, expand);

    if(!spacer || !layout->apply || !layout->editor){
        w95_layout_destroy(layout->root);
        *layout = (s_editor_layout){0};
        return false;
    }

    return true;
}

/*========================================================================*/

static bool editor_layout_draw(s_w95 *ctx, s_editor_layout *layout, s_w95_code *code){
    if(!w95_layout_bind(ctx, layout->root)){
        return false;
    }

    bool apply = false;

    if(w95_layout_select(ctx, layout->actions, layout->apply)){
        apply = w95_button(ctx, "Apply");
    }

    if(w95_layout_select(ctx, layout->root, layout->editor)){
        w95_code_editor(ctx, "Source", code, NULL);
    }

    return apply;
}
```

Call the initializer once, call the draw function inside the desired window or tab client each frame, then call `w95_layout_destroy(layout.root)` at shutdown. Binding arranges the whole tree in the active client. Select each leaf using the tree that directly contains it. Selection supplies geometry for the next widget. Test its return value before submitting the widget so a hidden or removed leaf also stops participating in input.

| Operation | Contract |
| --- | --- |
| `w95_layout_create`, `w95_layout_create_ex` | Create a grid, horizontal box or vertical box. The extended form accepts the application's allocator. Allocation failure returns `NULL`. |
| `w95_layout_add_widget`, `w95_layout_add_spacer`, `w95_layout_add_layout` | Return a nonzero item handle scoped to the parent tree, or zero on failure. Attaching a child transfers ownership to its parent. A child can have one parent. Cycles and overlapping grid cells are rejected. |
| `w95_layout_move` | Update a grid item's row, column and spans together. A zero span means one track. |
| `w95_layout_set_hint`, `w95_layout_align` | Change a widget, spacer or child layout's size policies or alignment. |
| `w95_layout_set_visible` | A hidden item takes no space and its descendants become invisible. Its grid address remains reserved. |
| `w95_layout_remove` | Retire the handle. For an attached child, removal transfers ownership back to the caller. Save the child pointer when creating it so you can reattach or destroy it. |
| `w95_layout_destroy` | Release the tree and its attached descendants. Destroying an attached subtree first detaches it. A caller-owned widget model has its own lifecycle. |
| `w95_layout_measure`, `w95_layout_arrange` | Measure requirements up the tree or arrange the tree in a supplied rectangle. Both report success. The solver can run without a GUI context. |
| `w95_layout_bounds`, `w95_layout_geometry` | Read the most recently arranged tree or item bounds. Hidden or missing items return an empty rectangle. |
| `w95_layout_has_item`, `w95_layout_visible` | Test membership and visibility through all ancestors. Use item handles only with their originating tree. |
| `w95_layout_invalidate` | Mark the tree and its ancestors dirty. Public mutation functions already invalidate on changes. |

## Frame updates and small containers

A complete retained tree can be measured and arranged before its first draw. Immediate submission discovers children as widgets run. It caches the measurements and topology and reuses them in subsequent frames. When changing a hierarchy or switching tabs, newly discovered cells and nested measurements can settle over subsequent frames. A container resize with an established tree reuses its measurement and arranges its children within the new bounds. Interaction at each submission uses the rectangle actually drawn that frame. An event-driven host should submit another frame when `w95_layout_pending(ctx)` is true after `w95_end_frame`.

When space is tight, tracks shrink proportionally according to the difference between their preferred and minimum sizes. If the total minima still exceed the available extent, later items are clipped at the client edge and may receive a zero width or height. Scrollable clients can expose that content by providing a larger logical canvas. Pass zero for the content extents to `w95_scroll_panel_begin` to use the measured minimum, or give explicit logical content extents when needed. The panel combines these extents with the previous submission's measured minima to decide which scrollbars to display. Windows with `W95_WINDOW_SCROLL_X` or `W95_WINDOW_SCROLL_Y` similarly use measured client minima.

Add `W95_WINDOW_LAYOUT_MINIMUM` to the window flags to include measured client minima, padding, title and borders in the window’s resize limits. An explicit maximum from `w95_window_limits` still caps that dimension. The workspace may further constrain the outer window. For draggable panes, draw a splitter in its layout slot and open a returned child client with `w95_split_region_begin`. [Splitter examples](arrangement.md)

## Custom views

Use `s_w95_viewport v = w95_viewport(ctx, "Scene", true)` to submit one expanding slot with the same window and popup routing, focus and left-button capture as other widgets. Its `bounds` are logical pixels and its `action` is an ordinary `s_w95_action`. A held drag can continue outside the rectangle. Passing true transfers the hovered vertical wheel steps into `v.wheel` and consumes them before enclosing scroll panels handle input. Passing false leaves the wheel available to parent widgets.

Draw inside `v.bounds` using `w95_picture` or custom primitives. For overlays that can extend outside the rectangle, push a clip to those bounds and pop it after a successful push. For a texture covering the whole slot, convert a hovered logical X coordinate to its pixel index with `(int)((double)(w95_input(ctx)->mx - v.bounds.x) * width / v.bounds.w)`, and similarly for Y. Use the actual image rectangle for a letterboxed view. A [depth-tested raster](../API.md#per-pixel-depth-and-picking) can supply both the texture and the picked object ID. Keep any submitted texture alive until after rendering and release it before destroying its renderer.
