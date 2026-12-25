# Icons, images and captions

Use `w95_image_button(ctx, "Save", image)` for a native-size image followed by a caption. This already worked in the original API. The button scales an oversized image down to fit, while stretching its layout slot leaves a smaller image at its supplied dimensions. A hidden label such as `"##save"` gives the image-only button an ID. The same convention works on the new content buttons.

## How the existing image path fits together

The [original header](https://github.com/unix-based-system/W95/blob/5989ba7/w95.h) already shared `w95_widget_image` across buttons, labels, list rows, bitmap combos, toolbars, sheet cells and section headers. The helper combined a borrowed `s_w95_image` with a single text run. It handled proportional reduction and horizontal alignment. The layout offered no way to enlarge an icon with its button or move it above the caption.

The helper now adapts those calls to the same `s_w95_content` layout used by the new controls. It selects `W95_ICON_NATIVE` to preserve their size policy. Measurement and painting both use `w95_content_plan`. A texture handle, logical dimensions and normalized UVs still identify each image. The [stock atlas](#atlas-backends-and-origin) and application textures share the same draw commands. Decoding files, resampling pixel buffers and placing images in plot coordinates remain separate operations.

## One button for the image and text

```c
s_w95_image disk = w95_stock_icon(ctx, W95_ICON_SAVE, 16, 1);
s_w95_content save = w95_content(disk);
save.spacing = 6;
save.padding_x = 4;
save.padding_y = 2;
save.min_height = 12;
save.max_height = 32;
save.overflow = W95_CONTENT_ELLIPSIS;
w95_layout_next_hint(ctx, (s_w95_layout_hint){
    .x.policy = W95_SIZE_EXPANDING,
    .y.policy = W95_SIZE_EXPANDING
});

if(w95_content_button(ctx, "Save##file", save, W95_BUTTON_DEFAULT)){
    save_document();
}

w95_tooltip(ctx, "Save this document");
```

The label supplies the widget ID. One `w95_interact` call covers the whole face, including padding. Focus, default and cancel handling, Enter, Space, mouse capture, the pressed offset and `w95_set_disabled` use the ordinary button implementation. The toggle variant updates a caller-owned flag and returns true when activated.

```c
s_w95_content play = w95_content(w95_stock_icon(ctx, W95_ICON_PLAY, 16, 1));
play.position = W95_ICON_ABOVE;
play.scale = W95_ICON_FIXED;
play.height = 24;
w95_content_toggle(ctx, "Play", play, &playing);

s_w95_content thumbnail = w95_content(photo);
thumbnail.linear = true;
thumbnail.scale = W95_ICON_FIT;
w95_content_button(ctx, "##preview", thumbnail, W95_BUTTON_NORMAL);
```

`photo` can be a whole texture or a normalized UV subregion. Set the logical `width` and `height` of the source image, including its aspect ratio. See [image decoding and texture ownership](images.md). An empty image gives a text-only caption. An explicit glyph string takes precedence over an image.

```c
s_w95_content symbol = w95_content((s_w95_image){0});
symbol.font = symbols;
symbol.glyph = "\xee\x80\x80";
symbol.scale = W95_ICON_FONT;
symbol.factor = 1.25f;
symbol.tint = W95_COLOR_BLUE;
symbol.position = W95_ICON_AFTER;
w95_content_button(ctx, "Save", symbol, W95_BUTTON_NORMAL);
```

The example uses U+E000 from a font registered by the application. The selected text font remains active for the caption. The glyph uses its own font and gets rasterized at the target size. A merged icon font can also supply inline UTF-8 symbols in ordinary labels, menus, plot legends, annotations and node titles.

## Sizing and clipping

`w95_content(image)` starts with centered, height-driven content, the theme spacing, no extra padding and nearest-neighbor image sampling. A zero-initialized descriptor starts left aligned with zero gap. All lengths are logical pixels.

| Field | Behavior |
| --- | --- |
| `position` | `W95_ICON_BEFORE`, `W95_ICON_AFTER`, `W95_ICON_ABOVE` or `W95_ICON_BELOW`. |
| `align`, `valign` | Move the pair together using `W95_LEFT`, `W95_CENTER`, `W95_RIGHT` and `W95_TOP`, `W95_MIDDLE`, `W95_BOTTOM`. |
| `spacing`, `padding_x`, `padding_y` | A negative gap uses the style spacing. A gap appears only between visible parts. Padding is per side, inside the button bevel. |
| `scale = W95_ICON_AUTO` | Use the available height. Stacked layouts reserve the caption line first. Width follows the original aspect ratio. |
| `W95_ICON_FIT` | Fit proportionally after reserving the caption and gap along the shared axis. A long label can consume all the available width. |
| `W95_ICON_FIXED` | Set `width` or `height` to derive the other dimension proportionally. Specifying both requests an explicit box. A glyph always maintains its own aspect ratio. |
| `W95_ICON_NATIVE` | Start at the supplied logical image dimensions or the glyph's natural metrics. |
| `W95_ICON_FONT` | Match the current text line height. |
| `factor`, `text_scale` | Independent positive multipliers. Zero uses 1. |
| `scale_together` | Scale the measured pair to fit the slot. The gap stays fixed and the caption is measured again at the new size. |
| `min_width`, `min_height`, `max_width`, `max_height` | Apply proportional bounds. The available rectangle and positive maximums take priority over minimums. Zero leaves a bound unset. |
| `integer_scale` | Round image enlargement down to whole multiples of the supplied height when permitted by the bounds. Small slots still allow proportional reductions. |
| `overflow` | `W95_CONTENT_CLIP` clips excess text. `W95_CONTENT_ELLIPSIS` reserves three dots and truncates on a UTF-8 character boundary. `W95_CONTENT_SHRINK` reduces both parts proportionally if needed. Tiny slots may still clip or hide a part. |
| `tint`, `text_color`, `background` | Packed straight-alpha RGBA. Zero uses an unmodified image, the theme ink for lettering and a transparent image background. A nonzero background fills the icon rectangle before drawing its pixels. |
| `linear` | Request bilinear sampling. The atlas path insets UVs by half a texel when filtering to avoid neighboring cells. For application-owned sheets, provide padded UVs or gutters. |

The intrinsic size uses the style icon size for automatic policies. The button hint includes icon, caption, gap, padding and frame. The final placement uses the actual client rectangle every frame. For elastic grids, override the button's natural maximum-width and fixed-height policies using `w95_layout_next_hint`. No stretched measurement is fed back to the next frame.

`w95_measure_content(ctx, text, content)` returns a rectangle at the origin with the intrinsic padded size. `w95_draw_content(ctx, rect, text, content)` clips and paints inside an existing rectangle without creating an input target. Both take literal text, including any `##` characters, and are intended for single-line captions. Pass `NULL` for no text. The descriptor, image handles and glyph string are borrowed during submission. Keep textures alive until rendering is complete.

## Widget coverage

| Surface | Integration |
| --- | --- |
| Labels and controls | `w95_content_label`, `w95_content_button`, `w95_content_toggle`, `w95_content_checkbox` and `w95_content_radio` share the caption planner. |
| Feedback | `w95_content_status` and `w95_content_tooltip` take a descriptor after the text. |
| Windows and dialogs | Append a borrowed image to the usual arguments of `w95_begin_window_image`, `w95_image_message_box` and `w95_image_confirm_box`. The first replaces the procedural title icon. The latter two reserve space beside the wrapped message. |
| Menus and context menus | Set `.flags = W95_MENU_ICON(W95_ICON_SAVE)` on a popup item. A checked mark has priority in the existing left gutter. The macro uses the upper 16 bits of the flags. |
| Groups, tabs and tables | `w95_content_group_begin` takes one descriptor. `w95_content_tabs_begin` and `w95_content_table` append a borrowed array of one descriptor per tab or column, in source order. Use the usual group and tab end calls. Set row height to leave space for the table header. Table cell callbacks can submit any content widget. |
| Existing image fields | `w95_image_label`, image buttons, toolbars, bitmap combos, completion lists, icon views, virtual lists, file views, hierarchy cells, spreadsheet images and accordion headers share the image and caption painter. They keep their native image sizing policy. |
| Specialized drawing | For plots and node editors, supply inline symbols in text or call `w95_draw_content` inside a custom clipped overlay. Their geometry and hit testing remain application specific. |

## Atlas, backends and origin

The first eight icons are the desktop artwork from [assets/demo-icons.png](../assets/demo-icons.png), embedded byte for byte as `w95_icon_png` in [w95.h](../w95.h). The demo's `demo_icon` in [demos/demo.c](../demos/demo.c) calls `w95_stock_icon`. The toolbar, simulated drives, dialogs and file browser borrow regions of the same texture. The PNG is a source asset. Applications never have to open it at runtime. Builds with `W95_NO_IMAGES` or `W95_NO_PNG_DECODE` use the original indexed `w95_icon_art` fallback at the same positions, enlarged from 16 pixels for larger sizes.

The new command icons use original W95 drawing instructions in `w95_icon_command`. The atlas builder draws the shapes separately at 16, 24 and 32 pixels, including native-grid circles and strokes. The project distributes its artwork under the [repository MIT license](../LICENSE). The original PNG entered the repository in commit `cfc353d`. The repository records no separate attribution for that sheet. The command drawings use no externally sourced icon files. The [embedded text font notices](font-license.md) apply separately.

The public `e_w95_stock_icon` values use the `W95_ICON_` prefix. The original eight values retain their order.

| Group | Names |
| --- | --- |
| Desktop | `COMPUTER`, `DRIVE`, `FOLDER`, `DISPLAY`, `PAGE`, `NETWORK`, `PICTURE`, `CHART` |
| Documents | `NEW`, `OPEN_FILE`, `SAVE`, `SAVE_AS`, `OPEN_FOLDER`, `PRINT`, `IMPORT`, `EXPORT` |
| Editing | `COPY`, `CUT`, `PASTE`, `UNDO`, `REDO`, `DELETE`, `SEARCH`, `REFRESH` |
| System | `SETTINGS`, `INFORMATION`, `WARNING`, `ERROR`, `HELP`, `LOCK`, `UNLOCK`, `USER` |
| Media and view | `PLAY`, `PAUSE`, `STOP`, `ZOOM_IN`, `ZOOM_OUT`, `EXPAND`, `COLLAPSE` |

The supplied OpenGL and GLFW adapters register the stock texture during creation. A custom backend allocates `W95_ICON_ATLAS_WIDTH * W95_ICON_ATLAS_HEIGHT * 4` bytes, calls `w95_icon_atlas(rgba)`, uploads the top-down RGBA8 pixels and calls `w95_bind_icon_atlas(ctx, texture)`. It may then release the CPU copy. The backend owns the texture and releases it after the last draw. Bind zero to detach. The new atlas is 256 × 360 pixels, or 360 KiB in RGBA8. Using the public dimensions also accommodates future additions. Recompile both sides and regenerate UVs with `w95_stock_icon` when upgrading.

`w95_stock_icon(ctx, id, logical_size, scale)` returns an empty image for an invalid index, missing texture or nonpositive size or scale. It chooses the smallest available variant covering the requested physical size, up to 32. The structured automatic policies reselect the variant from the final size and `w95_pixel_scale(ctx)`. Native mode keeps the original UVs.

Custom renderers should honor `s_w95_command.linear` per draw. `w95_picture_filtered` takes the same arguments as `w95_picture` plus this final boolean. Ordinary draws use nearest-neighbor sampling. For offline high-quality reductions, see the [image resampling API](resampling.md).
