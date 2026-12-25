# Styling controls

Start with `w95_theme_apply(ctx, W95_THEME_MODERN_DARK)` for a complete preset. A skin is useful when a control needs different drawing or a different natural size. The same widget continues to own its ID, hit tests, keyboard handling, state transitions and return value.

## A local control skin

This example adds a colored stripe to a button without changing the action. Its measurement adds room for the stripe. The drawing callback owns the entire button, including the text and focus indicator. It hands buttons with images back to W95.

```c
/*========================================================================*/

static void run_size(const s_w95_skin_item *item, s_w95_pair *size, void *user){
    (void)user;

    if(!item->image.texture){
        size->x += 12;

        if(size->y < 30){
            size->y = 30;
        }
    }
}

/*========================================================================*/

static bool run_draw(s_w95 *ctx, const s_w95_skin_item *item, void *user){
    (void)user;

    if(item->image.texture || !item->text){
        return false;
    }

    const s_w95_style *style = item->style;
    s_w95_action a = item->action;
    s_w95_rect area = item->bounds;
    s_w95_color ink = a.disabled ? style->disabled : style->text;
    s_w95_color stripe = a.disabled ? style->disabled : style->accent;
    s_w95_color fill = a.held ? style->shadow : a.hovered ? style->light : style->face;
    w95_box(ctx, area, fill, 0, style->shadow, 1, style->button_radius, W95_CORNER_ALL);

    if(area.w > 12 && area.h > 8){
        w95_fill(ctx, (s_w95_rect){area.x + 5, area.y + 4, 3, area.h - 8}, stripe);
        int y = area.y + (area.h - w95_font_line(ctx)) / 2;
        w95_text_n(ctx, area.x + 12, y, item->text, item->text_bytes, ink);
    }

    if(a.focused){
        w95_focus_ring(ctx, w95_inset(area, 2));
    }

    return true;
}

/*========================================================================*/

static bool run_button(s_w95 *ctx){
    s_w95_skin skin = {.draw = run_draw, .measure = run_size};
    bool pushed = w95_push_skin(ctx, W95_SKIN_BUTTON, skin);
    bool clicked = w95_button(ctx, "Run simulation##run");

    if(pushed){
        w95_style_pop(ctx);
    }

    return clicked;
}
```

Install the same `s_w95_skin` in `style.skin[W95_SKIN_BUTTON]` before applying or registering a theme to change all ordinary buttons. Leave either callback null to inherit that part of W95's behavior. A drawing callback can also return false for an individual item. Any graphics already emitted remain in the draw list. Return false before drawing if you want an unmodified fallback.

## What callbacks receive

- `measure` receives the proposed intrinsic size in logical pixels. Adjust `size->x` and `size->y` in place. The normal layout hints, available space, explicit widths and fixed cells still apply. An initial width of zero often means the control normally expands across its slot. Measurements may be repeated, including for offscreen tabs. Keep this function deterministic and free of side effects.
- `draw` receives the final `bounds` and the intersection with the current `clip`. The clip is already active. W95 skips the callback for entirely clipped items. Draw with primitives such as `w95_box`, `w95_fill`, `w95_text_n`, `w95_picture` and `w95_focus_ring`. Balance any local clip pushes. Do not submit widgets, change focus or alter the layout in a skin.
- `item->style` references the active style. `action` contains hover, press, hold, release, click, focus and disabled flags. `selected` is separate from the current click. Choices show their submitted value and the application receives the new value when the widget returns.
- Treat the item, text and image descriptors as borrowed for the callback. Use `text_bytes` to omit a hidden ID suffix from a label. A label can be null. Keep user data alive for every style or theme that references the skin. Textures must survive rendering. Theme files omit callback and user pointers.

## Control coverage

Names in this table use the `W95_SKIN_` prefix.

| Kind | Drawing responsibility and data |
| --- | --- |
| `BUTTON`, `TOGGLE` | Full control. `value` is the button kind or the submitted toggle value. Text and the optional image are supplied. |
| `CHECKBOX`, `RADIO` | Full control, including label. `part` is the mark. A three-state checkbox has values 0, 1 and 2. A radio receives its checked state. |
| `SLIDER` | Entire control. `part` is the handle. `minimum`, `maximum` and `value` are in application units. For a single slider `secondary` is the track. With `range` set, `value` and `high` are the endpoints, `secondary` is the upper handle and `selected` identifies upper-handle focus. Both handles keep their own keyboard stops. |
| `PROGRESS`, `SEPARATOR` | Noninteractive controls. Progress supplies a clamped fraction and the filled extent in `part`. |
| `SCROLLBAR` | Entire bar, including arrows where present. `part` gives the thumb slot, `vertical` the orientation, `value` the offset, `maximum` the last offset, `high` the page size and `selected` the thumb drag. The standalone widget is measured. Embedded bars use the space reserved by their host. Choose `W95_SCROLL_SLIM` for arrow-free interaction geometry. |
| `TAB` | One tab. `value` is its index, `part` its caption target and `secondary` its close button, if present. A replacement should draw its own close affordance. Explicit tab widths prevail. The strip takes the tallest measured tab. |
| `COMBO` | The closed field and arrow of `w95_combo` and `w95_bitmap_combo`. `selected` indicates an open list. `value`, `text` and `image` describe the current entry. `part` is the arrow, `secondary` the field. The popup list keeps separate scrolling and selection behavior. |
| `INPUT` | Frame and focus treatment. `part` is the text area and `secondary` the optional scrollbar area. W95 still draws the scrollbar, text, selection and caret. Plain and multiline edits and password fields accept measurement. Embedded editors use their host's geometry. Password callbacks receive `masked = true`, null text and zero text bytes. |
| `GROUP`, `PANEL` | Container decoration. The group skin owns the border and caption in `part`. A panel is transparent by default, with the padded client in `part`. Child widgets draw afterward. |
| `TREE` | Measure once for a uniform row height. Draw each visible row. `id` identifies the tree, `value` the source node index, `high` its expansion state, `part` the branch disclosure and `secondary` the content area. A leaf has an empty disclosure. |
| `SPLITTER` | One divider. `part` is the surrounding pane pair. `vertical` denotes a left/right split. `value` is the first pane size. Locked dividers set `read_only`. Simple and docked splits measure the perpendicular thickness. The explicit thickness passed to `w95_splitter_regions` takes precedence. |

## Sizing and compatibility

Use `W95_CHECK_SWITCH` for wide checkbox switches, `W95_CHECK_FLAT` for filled checks and `W95_CHECK_DIAMOND` for workstation-style radios and beveled checks. Table cells keep compact square marks. `radio_size` zero follows `check_size`. `slider_handle` uses positive components to override its width or height. Set `splitter_size` to zero for the classic five-pixel divider. Group and tab padding accept independent X and Y values. A negative inherited padding component selects the theme's fallback. Label `paragraph_gap` adds space after explicit newlines, leaving soft wraps unchanged.

Use `w95_bitmap_tree(ctx, "Parts", nodes, images, count, &selected)` to supply a parallel image array in source-node order. An empty image leaves that row text-only. Tree indentation, icon size and row spacing contribute to the rendered geometry. The original `w95_tree` API and node layout are unchanged.

The [control regression tests](../tests/skin_controls.c) exercise callback sizing, stock fallback, clipped drawing, disabled and keyboard interaction, all seven presets, nested overrides, split geometry and password masking.
