# Themes and scoped styles

[Compare the five presets](../README.md#runtime-themes) · [Open the editor](https://unix-based-system.github.io/W95/?styles&theme=3) · [API index](../API.md#themes-and-style-scopes)

## Start and switch

`w95_create(NULL)` gives a Windows 95 Classic desktop. To use Modern Dark throughout an existing application, call `w95_theme_apply(ctx, W95_THEME_MODERN_DARK)` before submitting a frame. The alternative constructor `w95_create_themed(NULL, W95_THEME_MODERN_DARK)` selects it at creation. Both use the same context and rendering API.

| Demo option | Built-in ID | Appearance |
| --- | --- | --- |
| `--theme 0` | `W95_THEME_CLASSIC` | The original gray, inset fields, two-level bevels, dotted focus and embedded type |
| `--theme 1` | `W95_THEME_DARK` | The same compact geometry with charcoal surfaces and bright plot traces |
| `--theme 2` | `W95_THEME_WINDOWS_2000` | Warm gray controls, blue gradient, taller title and adjusted scroll and check sizes |
| `--theme 3` | `W95_THEME_MODERN_DARK` | Flat panels, subtle shadow, rounded buttons, slim scrollbars, switches and underline tabs |
| `--theme 4` | `W95_THEME_MODERN_LIGHT` | Light surfaces, filled check marks, thin borders, blue highlights and roomier rows |

For a menu or preferences panel, enumerate `w95_theme_count(ctx)` entries. Resolve each index with `w95_theme_id(ctx, index)`. Store the selected ID. Apply it **before the first widget of the next frame** for a consistent switch across all windows.

```c
if(requested != w95_theme_current(ctx) && w95_theme_apply(ctx, requested)){
    const char *name = w95_theme_name(ctx, requested);
    printf("Selected %s\n", name);
}
```

Open **View → Theme** in Desktop Explorer. **View → Dark mode** keeps the original Classic/Dark shortcut. **Display Properties → Appearance** lets you preview, apply or cancel changes. A fixed wallpaper swatch stays independent of the theme. Choose **Theme desktop** to follow the preset. **View → Style editor** opens the [editor and file tools](theme-format.md). The editor works over the other windows, including the code, table, node, plot and engineering examples.

## Customize and register

`w95_theme_defaults(id, &copy)` resolves a built-in from scratch. Use `w95_theme_get(ctx, id, &copy)` for a registered theme or legacy palette. Use a detached output variable. A copy of `*w95_style(ctx)` includes all current overrides. Edit the copy, then use `w95_style_apply(ctx, &copy)` to install it while retaining the current theme ID. This refreshes type and plot defaults too.

```c
s_w95_style desert;
w95_theme_defaults(W95_THEME_WINDOWS_2000, &desert);
desert.face = 0xc3b69fffu;
desert.light = 0xe7d9c2ffu;
desert.shadow = 0x746753ffu;
desert.title = desert.title_end = 0x664335ffu;
w95_theme_accent(&desert, 0x744426ffu);
int desert_id = w95_theme_add(ctx, "Desert", "Warm desktop palette", &desert);

if(desert_id >= 0){
    w95_theme_apply(ctx, desert_id);
}
```

- Register once per context. The name and optional description are copied, with room for 63 and 191 bytes respectively. Custom IDs are stable until removal. Persist a file or a name across runs. Numeric IDs belong to one context.
- `w95_theme_update` replaces a registered copy. `w95_theme_reset` restores the original registration. Resetting the active built-in reapplies its factory values. Applying a working copy never mutates the built-in or the registry.
- `w95_theme_remove` rejects built-ins and outstanding style scopes. Removing the active registration selects Classic. A removed ID stays invalid. New entries reuse reserved storage. Borrowed custom names and descriptions can move when the registry changes.
- Styles copy font handles, callback functions, images and user pointers by value. Keep referenced resources alive for the lifetime of every active, registered and saved copy. Reattach these application resources after [loading a theme](theme-format.md).

## Properties and geometry

Use `w95_style_property(key)` from zero through `W95_STYLE_COUNT - 1` for the property name, editor section, type and bounds. These are also the supported file keys. `w95_style_read`, `w95_style_write` and `w95_style_equal` operate on a single property. The write function validates the range and expects the corresponding `u_w95_value` member. Use `integer` for flags and enumerations. Keep raw struct writes within those same bounds.

| Purpose | Examples |
| --- | --- |
| Frames and elevation | `surface_mode`, `border`, `bevel`, `window_border`, `window_radius`, `button_radius`, `shadow_offset`, `window_shadow`, `gradients`, `antialias` |
| Interaction | `button_hover`, `button_active`, `button_disabled`, `input_read_only`, `focus_mode`, `focus_width`, `check_mode`, `tab_mode`, `scrollbar_mode` |
| Layout | `control_h`, `minimum_size`, `spacing`, `grid_spacing`, `frame_padding`, `group_padding`, `cell_padding`, `slider_handle`, `tree_indent`, `paragraph_gap` |
| Type and imagery | `type[W95_TYPE_TITLE]`, `icon_size`, `icon_gap`, `icon_side`, `title_align`, `button_align`. See [typography](theme-typography.md). |
| Feedback | `accent`, `selection`, `selection_text`, `success`, `warning`, `error`, `info`, `opacity`, `disabled_opacity` |

A negative padding or spacing component marked as inheritable in the editor uses the corresponding control's fallback. Zero is a valid explicit gap. Box rows use `spacing`. Automatic grids accept separate horizontal and vertical gaps. Explicit tree spacing and fixed application dimensions still take priority. Use `w95_control_height(ctx)` and `w95_type_line(ctx, role)` for host-managed tracks. Give panels room to grow or provide a scrollable parent if users can select large fonts.

`w95_theme_accent(&copy, rgba)` sets related selection, tab, slider, progress, focus, link and visualization colors. It chooses black or white selection text by relative luminance. The accent becomes opaque. Set individual exceptions afterwards. `w95_style_write` edits only the chosen property. Supplemental colors generally use zero for inheritance, for example `button_text` falls back to `text`. Use a contrasting caption and an icon or text label for critical status.

## Local overrides

Each successful push saves the current GUI style, selected ID, plot state and pin flag. All style pushes use `w95_style_pop`. The context allocator grows a reusable stack on demand. The default `W95_STYLE_MAX_DEPTH` is 128. Check the return value before popping.

```c
if(w95_theme_push(ctx, W95_THEME_MODERN_LIGHT)){
    bool padding = w95_push_pair(ctx, W95_STYLE_FRAME_PADDING, (s_w95_pair){12, 5});
    bool radius = w95_push_int(ctx, W95_STYLE_BUTTON_RADIUS, 8);
    bool alpha = w95_push_float(ctx, W95_STYLE_OPACITY, 0.9f);
    w95_button(ctx, "Preview");

    if(alpha){
        w95_style_pop(ctx);
    }

    if(radius){
        w95_style_pop(ctx);
    }

    if(padding){
        w95_style_pop(ctx);
    }

    w95_style_pop(ctx);
}
```

The integer helper also accepts appearance modes and boolean fields. `w95_push_color(ctx, W95_COL_ACCENT, rgba)` derives a scoped accent. For a full style including different font roles use `w95_style_push`. The existing `w95_font_push` has its own matching `w95_font_pop`. Finish a window, container or deferred plot before popping its style.

A frame may inherit a scope pushed outside it. Pop that scope after the frame. An underflow inside a frame, overflow or leaked frame-local scope sets `w95_error(ctx)`. Frame end restores leaked scopes automatically. Check errors after `w95_end_frame` before starting the next frame.

## Advanced example

This example installs a custom preset once, then overrides just the launch button. The size callback reserves space for the stripe. The drawing callback gets the already resolved bounds and keyboard state. The caller still receives the ordinary button result.

```c
/*========================================================================*/

static bool install_lab(s_w95 *ctx){
    s_w95_style lab;
    w95_theme_defaults(W95_THEME_MODERN_DARK, &lab);
    w95_theme_accent(&lab, 0x81d8c6ffu);
    lab.type[W95_TYPE_TABLE].line_height = 18;
    lab.plot_grid = 0x33444bffu;
    int id = w95_theme_add(ctx, "Lab", "Signal inspection", &lab);

    return id >= 0 && w95_theme_apply(ctx, id);
}

/*========================================================================*/

static void lab_size(const s_w95_skin_item *item, s_w95_pair *size, void *user){
    (void)item;
    (void)user;
    size->x += 12;
}

/*========================================================================*/

static bool lab_paint(s_w95 *ctx, const s_w95_skin_item *item, void *user){
    (void)user;

    if(!item->text || item->image.texture || item->bounds.w < 18){
        return false;
    }

    const s_w95_style *s = item->style;
    s_w95_rect r = item->bounds;
    s_w95_action a = item->action;
    s_w95_color ink = a.disabled ? s->disabled : s->text;
    s_w95_color fill = a.held ? s->button_active : a.hovered ? s->button_hover : s->button;
    w95_box(ctx, r, fill, s->face, s->border_color, 1, s->button_radius, W95_CORNER_ALL);
    w95_fill(ctx, (s_w95_rect){r.x + 5, r.y + 4, 3, r.h - 8}, a.disabled ? ink : s->accent);
    w95_text_n(ctx, r.x + 12, r.y + (r.h - w95_font_line(ctx)) / 2, item->text, item->text_bytes, ink);

    if(a.focused){
        w95_focus_ring(ctx, w95_inset(r, 2));
    }

    return true;
}

/*========================================================================*/

static bool lab_run(s_w95 *ctx){
    s_w95_skin skin = {.draw = lab_paint, .measure = lab_size};
    bool accent = w95_push_color(ctx, W95_COL_ACCENT, 0xf6ca70ffu);
    bool custom = w95_push_skin(ctx, W95_SKIN_BUTTON, skin);
    bool run = w95_button(ctx, "Run acquisition##run");

    if(custom){
        w95_style_pop(ctx);
    }

    if(accent){
        w95_style_pop(ctx);
    }

    return run;
}
```

Call `install_lab(ctx)` during initialization and `lab_run(ctx)` when submitting the panel. Install a skin in `lab.skin[kind]` before registration to share it across the preset. See the [control coverage table](skin-controls.md), [chrome hooks](theme-typography.md) and [canvas paint contract](skin-science.md). The [editor source](../demos/demo_style.h) demonstrates custom switch and slider painting.

## Plotting and scientific views

The plot resolves inherited defaults when first requested. Later changes update fields that still match those defaults. An explicit `s_w95_series.color` wins over the eight `series` slots. An explicit categorical palette takes priority over those slots. The continuous colormap and numerical limits remain independent.

```c
s_w95_plot_style *plot = w95_plot_style(ctx);
plot->thickness = 2.25f;
plot->marker_size = 5;
plot->minor = 0x72809a44u;
plot->label = 0xe1e5edffu;
w95_plot_style_pin(ctx, true);
```

Pinning freezes the plot style across UI changes, including values equal to defaults. Call `w95_plot_style_pin(ctx, false)` to resume inheritance. Use explicit colors for zero-valued UI fallbacks. For a section of the interface, use [`w95_visual_style_push`](skin-science.md). The plot skin receives the outer frame and data rectangle in `bounds` and `part`. Returning true replaces the frame and background. W95 still draws the title, axes, data, legend and interaction overlay. A nonzero `minor` draws a subdivision halfway between sufficiently separated major grid lines in screen coordinates. Plot strokes use the plot antialias setting. Other drawing surfaces use the UI setting.

## Scale and accessibility

The combined adapter accepts a total framebuffer ratio from 0.25 to 8. Pass zero for automatic detection. For example, call `w95_glfw_begin_scaled(backend, 1.5f)` for 150%. The desktop editor offers 75%, 100%, 125%, 150%, 175% and 200%. For a separate backend see [logical coordinates and raster density](fonts.md). Repeated switches leave base geometry unchanged.

For stronger keyboard cues, use `W95_FOCUS_SOLID`, increase `focus_width`, choose a contrasting `focus` color and increase `minimum_size`. Retain visible labels for disabled and selected states. Custom skins are responsible for drawing the focus and state cues of the parts they replace. Test the final palette with the chosen contrast, font and display scale.

## Migration

- Rebuild every translation unit against the same header and compile options. The style and plot descriptors grew. Use named constants and designated initializers. Start a theme from a built-in to inherit visible opacity, text metrics and borders.
- The Classic and Dark IDs remain 0 and 1. Custom IDs start at `W95_THEME_CUSTOM` (5). Save a theme definition or a built-in name for future sessions. Applications retaining the return value of `w95_theme_register` continue to work.
- If an older INI uses an unavailable base, choose a [supported base](theme-format.md#version-1-format) and remove any out-of-range `check_mode`, `scrollbar_mode` or `title_mode` entries to inherit its defaults.
- The existing `w95_theme_apply(ctx, dark ? W95_THEME_DARK : W95_THEME_CLASSIC)` path preserves existing host sizing and window options between legacy palettes. Use `w95_theme_add` for a full preset. The other built-ins and full presets install geometry and window policy as well as color. Reapply any permanent application policy after a switch.
- Existing direct edits of `w95_style(ctx)` remain supported. To refresh derived type and plot settings immediately, make a detached copy, edit it and call `w95_style_apply`. Apply a runtime theme before building the frame to avoid mixed styles.
- Keep frame-local scopes balanced. An intentional multi-frame override should be pushed before the first frame and popped after the last one.

## Adding a widget

1. Measure text and icons using the active role and shared content helpers. Derive a natural size from the control, frame and spacing metrics. Acquire the widget ID once and reuse it during measurement and painting.
2. Keep the existing layout submission, hit testing, capture, keyboard and validation paths. Pass a read-only description of the result to the optional skin. Skip expensive callback setup on ordinary hot paths.
3. Draw through the standard clipping and batching API. Use shared frames, boxes and focus rings. A callback returning false requests stock paint. Keep measurement free of drawing and state mutation. Draw callbacks should only issue drawing commands and balance nested clips. They run as trusted application C code.
4. Add editable fields to the schema and presets. Test missing values, import/export, disabled state, keyboard focus, nested overrides, small clips and equivalent interactions in Classic and Modern themes. Preserve data colors and application-owned state.

## Color roles and data

- `highlight`, `light`, `shadow` and `dark` form the raised and sunken edges. `window_shadow` is the translucent window shadow. `emboss` supplies the offset stroke for disabled captions. `accent` is used for thin marks and progress segments, while `selection` pairs with `selection_text`.
- `link`, `link_hover` and `link_visited` distinguish text links. Syntax uses `text`, `code_keyword`, `code_number`, `code_string`, `code_comment` and `code_directive`. Cached tokens and source text remain untouched.
- Plot defaults use `field`, `text`, `plot_grid` and `plot_selection` for the plot background, axis ink, grid and selection. `plot_down` and `plot_limit` color falling candles and specification limits. The `dark_palette` flag selects a brighter default categorical series palette. A custom scientific `colormap` and explicit dataset colors stay unchanged.
- The plot style follows a theme change only for individual fields that still equal the previous defaults. The default categorical palette is identified by its color array, count and discrete flag. To keep an override that happens to equal a default, use `w95_plot_style_pin`. A scoped plot style stores borrowed colormap descriptors by value. Keep the referenced color arrays alive while any active or saved style uses them.
- Node view `background`, `minor_color` and `major_color` default to zero, which selects `node_background`, `node_minor` and `node_major` from the drawing context. Set nonzero view colors for a fixed canvas. `node_error` and `node_warning` set status colors. Explicit port and link colors remain fixed unless you also supply a nonzero `dark_color`, used when `dark_palette` is true. Standalone diagram export has no GUI context and retains its print palette and regular link colors.
- Application textures and explicit cell colors remain application-owned. Pair a custom background with a suitable foreground. The order sheet keeps black text on its yellow reorder highlight in both themes.

![Source editor with unchanged source in classic and dark themes](widgets/code-themes.png)

![Order sheet with the same custom header and reorder highlight](widgets/sheet-themes.png)

![Studio patch with type-specific dark wire and socket colors](widgets/node-themes.png)

[Regression tests](../tests/themes.c) exercise context isolation, allocation failure, nested overrides, delayed window title recoloring, a click across a theme change, persistent camera state, dataset visibility, code selection and node colors. They inspect the public draw buffers. The images here are OpenGL framebuffer captures from Desktop Explorer and the standalone node demo.
