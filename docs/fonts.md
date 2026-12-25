# Fonts and text rendering

W95 includes an embedded UI font, an embedded source font, and a C99 TrueType reader and rasterizer. All three live in [w95.h](../w95.h). A new context uses the proportional bitmap at its original 15-pixel line height. The editor uses the original 8 × 15 cells. The static atlas doubles as the brush for filled shapes. Neither startup nor the default drawing path opens a font file or allocates a dynamic atlas.

Run `build/demo --fonts` to try the gallery. The **Buttons** page exercises the [shared content API](icons.md). **Fonts** loads a file, switches the desktop face, changes the preview size and demonstrates inline icons. **Inspector** reports the selected face, sample width, line metrics, code point coverage and cache statistics. Its atlas selector displays the stock texture, static text coverage or any dynamic page at actual size or scaled to fit. Try `build/demo --dark --font /path/to/face.ttf --scale 1.5` for a file-backed preview.

![W95 Symbols preview with inline icons](widgets/fonts-preview-dark.png)

## Registration and scope

Load fonts once, outside the repeated part of a frame. The bundled GL adapters already handle new textures. Custom backends should implement the [texture lifecycle](#custom-renderers) before drawing custom glyphs.

```c
s_w95_font ui = w95_font_load_file(ctx, "MyFont.ttf", "Interface", 0);

if(ui != W95_FONT_INVALID){
    w95_font_set_default(ctx, ui, 14.0f);
}
```

Submit widgets in the usual frame. A successful push applies to every call through the matching pop. Put a scope around a single widget, an entire window including its title, or the contents of a panel.

```c
w95_label(ctx, "Status");

if(w95_font_push(ctx, W95_FONT_CURRENT, 24.5f)){
    w95_label(ctx, "Results");
    w95_font_pop(ctx);
}

if(w95_font_push(ctx, W95_FONT_EMBEDDED, W95_FONT_LINE)){
    w95_button(ctx, "Classic");
    w95_font_pop(ctx);
}
```

- A handle belongs to one context. Zero is `W95_FONT_EMBEDDED`. `W95_FONT_INVALID` signals failure. IDs increase for the lifetime of a context. Never use another context's numeric handle, which can refer to an unrelated registration.
- Pass zero for the first face in a collection. A null or empty name uses the decoded family name or a generic name. Explicit names have room for 95 bytes plus a terminator. The embedded name `"W95"` is reserved. `w95_font_find(ctx, name)` uses exact matching and returns the newest matching registration. Use unique names for styles in one family.
- Enumerate `w95_font_at(ctx, index)` from zero until `W95_FONT_INVALID`. Index zero is the embedded face, followed by user faces in reverse registration order. `w95_font_info(ctx, id, &info)` returns borrowed name and family strings, the glyph count and source byte count. The strings remain valid through registration. A glyph count includes unmapped glyphs and can differ from the number of mapped code points.
- `w95_font_current`, `w95_font_size`, `w95_font_line` and `w95_font_metrics` read the current selection. Sizes are logical pixels per em for outlines and logical line height for the embedded face. The range is 1 through 512, with fractional values permitted. Zero retains the current size. The baseline is the integer distance down from the line top. Descent is normally negative. The line height rounds ascent minus descent plus any positive line gap up to a whole logical pixel.
- Setting the default inside a scope changes the selection restored at the outermost pop. Balance pushes even if a window or container is clipped. Switching sizes or faces does not mutate the theme. Control, title and row heights grow as necessary unless the application constrains their slots. Resize explicit rows and fixed layouts to accommodate the desired face. The [code editor](code-editor.md) has independent face and size options.
- Read `w95_error(ctx)` on failure before the next `w95_begin_frame`. Failed registrations leave existing handles and selections intact. `w95_font_remove` rejects the embedded face, stale IDs, selected or stacked faces and either participant of a merge. Remove merge rules and references first. A successful removal releases the source and requests cache invalidation. The context releases all remaining registrations when destroyed.

## Loading memory

```c
s_w95_font symbols = w95_font_load_memory(ctx, demo_symbols, sizeof(demo_symbols),
                                         "Symbols", 0, W95_FONT_BORROW);
```

The example uses [the demo array](../demos/demo_symbols.h). Supply the byte count of the actual data when loading through a pointer.

| Mode | Lifetime |
| --- | --- |
| `W95_FONT_COPY` | W95 allocates and parses its own copy. The input may be released when the call returns. |
| `W95_FONT_BORROW` | Keep all bytes immutable and accessible until successful removal or destruction. Static arrays are suitable. |
| `W95_FONT_TAKE` | Pass a writable allocation from the context's allocator. On success W95 owns and frees the block. On failure it remains yours. |

With image and PNG decoding enabled, `w95_font_load_zlib(ctx, data, bytes, unpacked, name, face)` accepts one zlib stream with a known exact decompressed byte count. It reuses the bounded DEFLATE decoder in the header and checks the Adler checksum. The input can be released after return. This API does not parse ZIP, gzip, WOFF or WOFF2 containers. The default `W95_FONT_FILE_LIMIT` is 64 MiB per font and applies to compressed and decoded input. Supply a smaller limit before including the header for constrained deployments.

## Icon fonts and fallback

A merge adds an ordered lookup rule to a base face. No font files or bitmaps are rewritten. The following example uses the original demo save glyph. For another TrueType icon font, substitute its documented Unicode range and UTF-8 bytes.

```c
#define ICON_SAVE "\xee\x80\x80"

s_w95_font_range icons = {
    .first = 0xe000, .last = 0xe003,
    .scale = 1.1f, .baseline = 1.0f,
    .advance = 18.0f, .spacing = 2.0f,
    .tint = W95_COLOR_BLUE
};

if(symbols != W95_FONT_INVALID){
    w95_font_merge(ctx, W95_FONT_EMBEDDED, symbols, icons);
}
```

While the embedded face is active, use `w95_button(ctx, ICON_SAVE " Save")`. For an icon above the caption or an icon with independent size and color, use [structured content](icons.md#one-button-for-the-image-and-text).

- The lookup order is priority rules with `.override = true`, the base face, then ordinary rules. Each group uses registration order. Every rule queries its source directly. To build a chain, register each fallback against the same base. A source's own rules never recurse. This also permits reciprocal rules.
- Ranges are inclusive. Zeroed bounds accept all code points. Set `exclude_first` and `exclude_last` to omit a subrange. An end of zero leaves the corresponding upper limit or exclusion unset. Repeat the call for disjoint ranges. Keep icon sources restricted to their actual mappings to prevent collisions with ordinary letters.
- A zero scale uses 1. Positive baseline adjustment moves the glyph downward. A positive advance centers each glyph's natural advance in a fixed logical width and suppresses pair kerning. Spacing adds logical pixels after a glyph. Tint zero inherits text ink. Use single-code-point ranges to tint specific symbols. Disabled and embossed ink take priority.
- `w95_font_has_glyph(ctx, id, cp)` tests the face's own character map. Text with no matching source uses U+FFFD from the selected face or the static replacement box. The missing counter records unresolved glyph draws. An invalid UTF-8 byte is decoded as U+FFFD and consumes one byte.
- `w95_font_clear_merges(ctx, base)` clears the base's rules. To return to the original desktop, clear any rules on `W95_FONT_EMBEDDED` and call `w95_font_set_default(ctx, W95_FONT_EMBEDDED, W95_FONT_LINE)`.

## DPI, caching and quality

All widget dimensions, text widths, cursor positions, clips, padding, scrollbars, focus rings and border strokes use logical coordinates. A host maps those coordinates to the framebuffer once. For the combined adapter call `w95_glfw_begin_scaled(backend, 1.25f)` instead of the integer entry point. Values from 0.25 through 8 specify the **total** pixels per logical unit. Pass zero for automatic per-frame monitor content scale on GLFW 3.3 or later. The fallback uses the backing ratio. The adapter converts GLFW window coordinates through the framebuffer and back into logical coordinates. Do not multiply a scale that already includes backing density by that density again.

For a separate backend, set `w95_set_pixel_scale(ctx, pixels_per_unit)` before submission. This accepts 0.25 through 8 and controls raster density. The host still supplies logical frame bounds and pointer coordinates, and scales the final viewport and scissors. `w95_pixel_scale(ctx)` reads this ratio. An application can combine a user zoom factor and monitor scale once, then independently change the logical font size or scale one button's content. Physical glyph positions snap to the pixel grid by default. Fractional scaling of a bitmap can produce uneven strokes. Use integer scaling and nearest sampling for pixel art.

```c
s_w95_font_config config = {
    .initial_size = 256,
    .max_size = 2048,
    .max_bytes = 16u * 1024u * 1024u,
    .size_step = 0.5f,
    .samples = 4
};
w95_font_configure(ctx, config);
```

These are the defaults. Zero fields select the defaults. Configure before drawing. The cache uses square alpha pages, a hash table indexed by face, glyph and quantized physical em size, and one texel of padding around ink. Text measurement reads advances and kerning without allocating glyphs. The first draw or `w95_font_preload(ctx, "0123456789")` rasterizes missing entries at the active size and density. Preload at each desired size. Repeated glyphs reuse their rectangles across frames, colors and compatible code points.

- Size quantization accepts steps from 1/64 through 16 physical pixels. Glyphs rasterize at 1 through 1024 physical pixels per em. Placement still uses the requested logical metrics. `subpixel` disables physical pixel snapping. `samples` controls 1 through 8 vertical samples with fractional horizontal span coverage. Filtering the resulting mask uses bilinear sampling. The renderer uses straight alpha. Color-space conversion and gamma-aware composition belong to the host.
- A shelf packer first tries existing pages, then adds a page with a larger side up to the configured maximum. An existing page never moves or resizes. A glyph can require a larger initial page. Each side must be 16 through 8192. At most `W95_FONT_MAX_PAGES` pages coexist. The byte limit covers retained alpha data and hash slots, up to 512 MiB. Source fonts, metadata, temporary raster buffers, transient rehash storage and GPU copies are separate. See [measurements](font-performance.md).
- `w95_font_stats(ctx)` reports cache entries, rasterizations, hits, missing draws, bytes, occupied texels and page count. `w95_font_page(ctx, index, &page)` exposes borrowed top-down alpha data, its texture ID, dimensions, used texels and dirty rectangle. Utilization is `page.used / (double)(page.width * page.height)`. Refresh borrowed pointers after cache changes.
- A full cache reports an error and uses a replacement box for an uncached glyph. Set `clear_on_full` for wholesale eviction at the next frame boundary. Provision enough space for one frame to avoid repeated churn. Manual `w95_font_clear_cache(ctx)` clears immediately when idle with no draw commands. During submission or while a completed draw list is outstanding, reclamation waits until the next `w95_begin_frame`. There is no individual glyph LRU.

## Custom renderers

The original 256 × 512 static coverage atlas remains independent. Build it with `w95_font_atlas` and use the public dimensions. Reserve texture 0 for white, 1 for the embedded atlas, and the top `W95_FONT_MAX_PAGES` values of `s_w95_texture` for `W95_FONT_PAGE_TEXTURE(index)`. The [stock RGBA atlas](icons.md#atlas-backends-and-origin) uses a separate renderer-owned texture. Rebuild consumers for the new `s_w95_command.linear` field. Use bilinear sampling when true and nearest otherwise. The supplied GL backend uses a sampler object, preserving application texture settings.

Register `w95_font_renderer(ctx, callback, user)` once per context. After `w95_end_frame` call `w95_font_sync(ctx)` before consuming commands. The callback has signature `bool callback(void *user, e_w95_font_event event, const s_w95_font_page *page)`. Map the supplied opaque texture ID to your resource. For a CPU renderer a direct page lookup during drawing also works.

| Event | Action |
| --- | --- |
| `W95_FONT_CREATE` | Allocate a texture and upload all rows. Sample white RGB with the supplied 8-bit coverage as alpha. |
| `W95_FONT_UPDATE` | Upload only `page->dirty`. The first byte is at `page->alpha + y * page->width + x` and the row stride is `page->width`. |
| `W95_FONT_DESTROY` | Release the resource. The ID can be reused after this call. |

A failed create or update leaves the upload pending. Return false, skip drawing and retry synchronization. Clean frames emit no uploads. Destruction is unconditional. Callbacks are synchronous and must not reenter W95. Keep the rendering context and callback target available during frame start, cache changes and teardown. Call `w95_font_renderer(ctx, NULL, NULL)` before destroying a custom renderer. Detaching retires its textures. A replacement receives full creates at the next sync. Complete or fence any asynchronous work before reusing resources. Draw data is valid until the next frame begins.

## Format and layout boundaries

The design follows [Dear ImGui's 1.92 dynamic font model](https://github.com/ocornut/imgui/blob/master/docs/FONTS.md) and its [renderer texture lifecycle](https://github.com/ocornut/imgui/blob/master/docs/BACKENDS.md). W95 uses separate fixed-dimension pages so existing commands retain their normalized UVs. The reader and rasterizer are original C code. The [stb_truetype source](https://github.com/nothings/stb/blob/master/stb_truetype.h) was a reference. No rasterizer code or font assets were imported from either project.

W95 reads TrueType `glyf` outlines in single fonts and indexed TTC faces. A filename ending in .otf works only when its internal outline format is supported. CFF, CFF2, color or bitmap-only faces, hint programs and variation-axis controls are unsupported. See the [OpenType file and table definitions](https://learn.microsoft.com/en-us/typography/opentype/spec/otff). The loader checks table slices, character maps, metrics, and glyph offsets. It validates individual streams and composite recursion on demand. A face can register and later report a malformed glyph. The reader limits recursion, component counts, point and edge storage, bitmap dimensions and scan work. It reads Unicode cmap formats 4, 12 and 13, horizontal kern format 0 and common GPOS pair adjustments. Simple contours and transformed components are flattened from quadratic curves and scan-converted with nonzero winding. Grayscale coverage has no TrueType hinting.

Text flows left to right. UTF-8 measurement, clipping, wrapping, hit testing and rendering share advances. Dynamic text widths saturate at `INT_MAX / 4` to leave space for margins and adjacent columns in integer layouts. Editing, deletion and selection move by Unicode scalar, with byte offsets and byte capacities. Code points outside the BMP and CJK work with suitable fonts. Wrapping prefers spaces and can break between scalars. The shared matcher and source search support exact UTF-8 and simple case-insensitive matches for ASCII and common Latin, Greek and Cyrillic letters. They do not normalize equivalent strings or implement full case folding. For locale-sensitive completion, supply a custom matcher.

There is no general [grapheme segmentation](https://www.unicode.org/reports/tr29/), mark positioning, ligature substitution, bidirectional reordering, Arabic joining or Indic shaping. Combining sequences and emoji clusters can span multiple caret stops. The standalone node PNG and SVG exporters retain their original embedded metrics. Fixed-size host layouts and explicit table and sheet row dimensions can still clip a larger face.

The original UI and mono data retain the [SIL Open Font License notice](font-license.md). W95 Symbols and the command drawings are original [MIT-licensed](../LICENSE) project assets. Applications must supply redistribution rights for their own fonts.

## Checking an integration

Run `make test-fonts` for ownership, selection, editing, glyph coverage, packing, texture callbacks, button interaction and malformed fonts. The cases use only the bundled fixture. [The parser test](../tests/tt_fuzz.c) also exports `LLVMFuzzerTestOneInput` when compiled with `W95_TT_LIBFUZZER` for use with a fuzzing runtime.

Run `make test-gl` for framebuffer comparisons, including glyphs at twice the logical resolution, partial uploads, texture retirement and restoration of application GL state. The [browser smoke test](../tests/web_smoke.py) switches faces and selects a local font in the WebGL gallery. See the [browser build instructions](../README.md#run-the-demo-in-a-browser).
