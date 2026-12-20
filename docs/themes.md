# Themes and scoped styles

Choose **Display Properties → Appearance → Theme** in Desktop Explorer. The six labeled samples show the proposed colors. **Apply** keeps the window open, **OK** applies and closes it, and **Cancel** discards the pending edits. **View → Dark mode** switches between the built-ins immediately. Both controls use the same C code in the desktop and WebAssembly demos.

![Desktop Explorer with Windows Standard on the left and Windows Dark on the right](widgets/themes.png)

The **Background** tab controls the wallpaper independently. **Theme desktop** follows the selected palette. Picking a fixed swatch or a custom RGB color keeps it across theme changes. The other Appearance controls still govern shadows, directory rows, pattern contrast and monitor preview size.

Try `build/demo --dark --gallery`, `build/demo --dark --sheet` or `build/demo --dark --widgets`. Change a setting, move a window, select spreadsheet cells or rotate a plot, then toggle the theme in **View**. The live context keeps the window placements, widget IDs and per-plot state. The separate `build/demo-nodes --dark` sample has a **Dark** checkbox.

## Use a built-in theme

`w95_create` starts with `W95_THEME_CLASSIC`. Apply a different palette before drawing the first affected widget. A frame boundary keeps all windows in sync. Existing draw commands retain their colors.

```c
w95_theme_apply(ctx, W95_THEME_DARK);
w95_style(ctx)->window_shadows = true;
```

The theme changes the colors of the existing `s_w95_style`. Both built-ins use the same pixel-aligned bevels, title decorations, dotted focus rings, layout and embedded fonts. Toggling the theme retains the current metrics, `window_shadows` and `window_overflow`. To customize a metric, use `w95_style(ctx)` directly or include it in a temporary style scope.

## Register a palette

Use a complete built-in as a starting point. Colors use `0xRRGGBBAA` or `W95_RGBA(r, g, b, a)`. Registration copies the value, so the local variable may go out of scope. Register once and keep the returned ID alongside your own display name.

```c
s_w95_style spruce;
int spruce_id = -1;

if(w95_theme_get(ctx, W95_THEME_CLASSIC, &spruce)){
    spruce.title = spruce.selection = spruce.accent = 0x12574affu;
    spruce.title_end = 0x418572ffu;
    spruce.desktop = 0x31564affu;
    spruce_id = w95_theme_register(ctx, &spruce);
}

if(spruce_id >= 0){
    w95_theme_apply(ctx, spruce_id);
}
```

The [full Spruce example](../demos/demo.c) also changes the face, bevels, inactive title, alternating rows and grids. [View the running custom theme](widgets/spruce.png).

## Preview a temporary style

```c
s_w95_style preview;

if(w95_theme_get(ctx, W95_THEME_DARK, &preview)){
    preview.padding = 8;

    if(w95_style_push(ctx, &preview)){
        w95_button(ctx, "Preview");
        w95_style_pop(ctx);
    }
}
```

Keep a style scope around a complete widget or container, including the end call. Plots defer painting until `w95_plot_end`. Scope a whole plot to style it independently. Each push saves the current GUI and plot styles. Pop restores both, including plot overrides changed inside the scope. A window that loses focus later in the frame uses the title colors captured when it was submitted.

## API and ownership

| Call | Behavior |
| --- | --- |
| `s_w95_style *w95_style(s_w95 *ctx)` | Borrows the active style of a valid context until its destruction. Direct edits affect subsequent draws. A theme application replaces the color fields. |
| `bool w95_theme_get(const s_w95 *ctx, int id, s_w95_style *style)` | Writes the specified built-in or registered palette with this context’s current metrics and window options to the caller’s output. Returns false on a null argument or invalid ID and leaves the output untouched. |
| `int w95_theme_register(s_w95 *ctx, const s_w95_style *style)` | Copies a palette into a context-local registry. Returns an ID starting at `W95_THEME_CUSTOM`, or −1 on a null argument, exhaustion or allocation failure. Entries are immutable until `w95_destroy`. Register a modified copy for another preset. IDs may denote different presets in different contexts. |
| `bool w95_theme_apply(s_w95 *ctx, int id)` | Changes colors and the dark palette preference without allocating. Returns false for a null context or unknown ID and leaves the current style intact. |
| `bool w95_style_push(s_w95 *ctx, const s_w95_style *style)` | Saves the previous state and installs a copy of the complete supplied style, including metrics. Returns false on a null argument or allocation failure. The caller retains its style. |
| `bool w95_style_pop(s_w95 *ctx)` | Restores the most recent saved state. Returns false for a null context or empty stack. A frame boundary does not pop scopes. The context owns and reuses the stack storage. |

Registry and stack growth use the context allocator. No theme registration or stack allocation is needed to switch between built-ins. Recompile all translation units together when upgrading because public style, port and link structures have gained trailing fields.

## Color roles and data

- `highlight`, `light`, `shadow` and `dark` form the raised and sunken edges. `window_shadow` is the translucent window shadow. `emboss` supplies the offset stroke for disabled captions. `accent` is used for thin marks and progress segments, while `selection` pairs with `selection_text`.
- `link`, `link_hover` and `link_visited` distinguish text links. Syntax uses `text`, `code_keyword`, `code_number`, `code_string`, `code_comment` and `code_directive`. Cached tokens and source text remain untouched.
- Plot defaults use `field`, `text`, `plot_grid` and `plot_selection` for the plot background, axis ink, grid and selection. `plot_down` and `plot_limit` color falling candles and specification limits. The `dark_palette` flag selects a brighter default categorical series palette. A custom scientific `colormap` and explicit dataset colors stay unchanged.
- The plot style follows a theme change only for individual fields that still equal the previous defaults. The default categorical palette is identified by its color array, count and discrete flag. To pin an override that happens to equal a default, assign it after applying the theme. A scoped plot style stores borrowed colormap descriptors by value. Keep the referenced color arrays alive while any active or saved style uses them.
- Node view `background`, `minor_color` and `major_color` default to zero, which selects `node_background`, `node_minor` and `node_major` from the drawing context. Set nonzero view colors for a fixed canvas. `node_error` and `node_warning` set status colors. Explicit port and link colors remain fixed unless you also supply a nonzero `dark_color`, used when `dark_palette` is true. Standalone diagram export has no GUI context and retains its print palette and regular link colors.
- Application textures and explicit cell colors remain application-owned. Pair a custom background with a suitable foreground. The order sheet keeps black text on its yellow reorder highlight in both themes.

![Source editor with unchanged source in classic and dark themes](widgets/code-themes.png)

![Order sheet with the same custom header and reorder highlight](widgets/sheet-themes.png)

![Studio patch with type-specific dark wire and socket colors](widgets/node-themes.png)

[Regression tests](../tests/themes.c) exercise context isolation, allocation failure, nested overrides, delayed window title recoloring, a click across a theme change, persistent camera state, dataset visibility, code selection and node colors. They inspect the public draw buffers. The images here are OpenGL framebuffer captures from Desktop Explorer and the standalone node demo.
