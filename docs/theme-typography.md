# Theme typography, icons and window chrome

Each `s_w95_style` contains a `type[W95_TYPE_COUNT]` array of `s_w95_typeface` records. The embedded face and monospaced editor atlas remain available in a dependency-free build. A single loaded TrueType face can serve several roles or several themes in the same context. W95 keeps one font registry and glyph cache per context.

## Configure a theme

This example uses an application-supplied face for titles and headings. Load the face once and retain the handle across frames. Use an actual bold or semibold face when that weight is available. The classic title painter preserves its double strike for the default font.

```c
s_w95_style style;
w95_theme_defaults(W95_THEME_MODERN_LIGHT, &style);
s_w95_font heading = w95_font_load_file(ctx, "Heading-Semibold.ttf", "Heading", 0);

if(heading != W95_FONT_INVALID){
    style.type[W95_TYPE_TITLE] = (s_w95_typeface){.font = heading, .size = 18, .line_height = 26};
    style.type[W95_TYPE_HEADING] = (s_w95_typeface){.font = heading, .size = 16};
}

style.type[W95_TYPE_TABLE].line_height = 20;
style.type[W95_TYPE_CODE] = (s_w95_typeface){.size = 18, .line_height = 22, .spacing = 1};
style.cell_padding = (s_w95_pair){6, 3};
style.header_padding = (s_w95_pair){6, 4};
style.icon_gap = 6;
w95_style_apply(ctx, &style);
```

| Role | Used for |
| --- | --- |
| `W95_TYPE_UI` | General control captions, labels and default text |
| `W95_TYPE_TITLE` | MDI titles and dialog titles |
| `W95_TYPE_MENU` | Menu bar, nested menu panels and context menus |
| `W95_TYPE_HEADING` | Section headings |
| `W95_TYPE_TOOLTIP` | Text and content tooltips |
| `W95_TYPE_TABLE` | Header and cell text, including callback tables, hierarchy views and spreadsheets |
| `W95_TYPE_CODE` | Editor cells, line numbers and status |
| `W95_TYPE_PLOT` | Plot text |
| `W95_TYPE_ANNOTATION` | Scientific and engineering annotations |
| `W95_TYPE_ICON` | Glyphs drawn by the content helpers |

Sizes, minimum line heights and character spacing use logical pixels. A line height above the natural font height adds space above and below the baseline. Smaller values preserve the natural height. Spacing adds to the glyph advance and the widths used for tab stops. The same pen determines text measurements, caret positions and drawing. The code editor keeps one cell per scalar and applies extra spacing and leading around its glyphs. Application-defined fixed widths and heights can still clip oversized content.

The UI role inherits the application default set by `w95_font_set_default`. A zero role field inherits its UI counterpart. The code role defaults to the embedded monospaced atlas, inherits a configured UI size, and keeps independent line height and spacing. Explicit editor options remain available, including `W95_FONT_CURRENT` to select the calling font. Explicit `w95_font_push` scopes take precedence over role faces and sizes. Pair each successful push with `w95_font_pop`.

Font IDs are local to the context that loaded the font. Reassign them when sharing styles across contexts or loading a saved theme. A missing face falls back to the context default, or the embedded face for code. Use `w95_font_merge` for fallback ranges and explicit symbol overrides. See [fonts](fonts.md) for ownership, atlas upload, missing glyphs, rasterization at display scale and [font licensing](font-license.md).

## Use a role in a custom widget

`w95_type_line` reads a role's line height without changing the active role. `w95_type_set` selects a role and returns the previous one. Save and restore that value within the same widget, including early exits. Invalid requests return `W95_TYPE_COUNT` without changing the active role. Switching roles requires no heap allocation. Use `w95_style_apply` or `w95_style_push` for immediate changes to style typography. Direct edits through `w95_style(ctx)` refresh on frame entry or role selection.

```c
e_w95_type_role saved = w95_type_set(ctx, W95_TYPE_HEADING);
int width = w95_text_width(ctx, "Dimensions");
int height = w95_font_line(ctx);
s_w95_rect area = w95_layout_slot(ctx);
w95_text(ctx, area.x + (area.w - width) / 2, area.y + (area.h - height) / 2,
         "Dimensions", w95_style(ctx)->text);
w95_type_set(ctx, saved);
```

For a local override, copy the active style, change the relevant role, then call `w95_style_push` and `w95_style_pop`. The current role follows the temporary style and then returns to its prior metrics. The dedicated role selector also works during a scoped style.

## Icons and alignment

`w95_content(image)` gives content the default gap. Set `style.icon_gap` to change it independently of widget spacing. A negative style gap follows `style.spacing`. Set `style.icon_side = W95_ICON_AFTER` to put default inline icons after the caption. To force a particular placement, set both a nonnegative content spacing and the desired position. Stacked placements retain their explicit above or below choice.

```c
s_w95_content save = w95_content(w95_stock_icon(ctx, W95_ICON_SAVE, 16, 1));
save.position = W95_ICON_AFTER;
save.spacing = 5;
w95_content_button(ctx, "Save", save, W95_BUTTON_NORMAL);
```

Full-color images retain their source colors unless the application specifies a tint. Glyph icons follow the icon role and `style.icon`, falling back to the text color. A per-content glyph font or tint overrides those defaults. `style.icon_disabled` can override disabled icon coloring. Automatic sizing uses `icon_size` for measurement and fits the available space when drawn. Choose `W95_ICON_NATIVE` to preserve the measured glyph size or source dimensions. See [icons](icons.md) for the atlas, custom images, glyphs, tab and table headers, and vertical alignment.

## Chrome and skin boundaries

| Skin | Drawing responsibility |
| --- | --- |
| `W95_SKIN_WINDOW` | Window fill and frame. The title rectangle is in `part`. |
| `W95_SKIN_TITLE` | Title strip, image and caption. Use `part` for the space left by the caption buttons. `selected` indicates the active window. A measurement callback can increase the height. |
| `W95_SKIN_WINDOW_BUTTON` | One control. `value` is 0 for close, 1 for maximize, 2 for minimize, 3 for restore, 4 for pop out and 5 for reattach. Return false to keep the built-in painter for unfamiliar controls. |
| `W95_SKIN_MENU` | Menu bar background |
| `W95_SKIN_MENU_ITEM` | Top-level entry or popup command. `value` carries the command number. |
| `W95_SKIN_POPUP` | Framed menu or other built-in popup background |
| `W95_SKIN_TOOLTIP` | Tooltip frame, image and text |
| `W95_SKIN_TABLE_HEADER` | Header face and caption. Resize, sort and keyboard handling remain with the table. |

A draw callback returns true to replace its assigned painting. Window dragging, resizing, title buttons and menu navigation retain their original input paths. A custom title can use the current focus state when submitted. The built-in title painter also recolors earlier title vertices if a later window takes focus in the same frame. Custom artwork is left untouched.

The window frame uses `window_border`, `window_radius`, `window_background` and `window_outline`. The existing `padding` controls the client inset. `resize_size` changes the resize target. `window_shadows` enables the signed `shadow_offset` and `window_shadow` color. Set `menu_padding`, `popup_padding` and `tooltip_padding` separately. A nonzero spreadsheet cell padding overrides the default theme cell padding.

[Typography tests](../tests/skin_fonts.c) exercise scoped role changes, context isolation, font removal, icon measurement and tint, custom title buttons, table and editor metrics, and tooltip geometry.
